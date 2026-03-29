#include "StateManager.h"

void StateManager::Update() noexcept
{
    if (!IsActive()) return;

    const auto& currentState{stateStack.back()};
    if (currentState && currentState->IsRunning() && !wantsToGoBack)
    {
        if (currentState->IsSoftState() && stateStack.size() > 1)
        {
            stateStack[stateStack.size() - 2]->Run();
        }
        // the current state runs last so it renders the screen over the previous
        // also BE WARY: if for whatever reason the previous state pushes a new state
        // then "currentState" is very likely to get invalidated due to std::vector resize
        currentState->Run();
    }
    else
    {
        if (currentState)
        {
            currentState->Exit();
        }
        stateStack.pop_back();
        if (!stateStack.empty())
            stateStack.back()->Resume();
        if (wantsToGoBack) wantsToGoBack = false;
    }
}

bool StateManager::IsActive() noexcept
{
    return !stateStack.empty() && !quit;
}
