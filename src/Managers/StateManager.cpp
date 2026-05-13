#include "StateManager.h"

void StateManager::Update() noexcept
{
    if (!IsActive()) return;

    const auto& currentState{stateStack.back()};
    if (currentState && currentState->IsRunning() && !wantsToGoBack)
    {
        currentState->Run();
        if (currentState->IsSoftState() && stateStack.size() > 1)
        {
            std::prev(stateStack.end(), 2)->get()->Run();
        }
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
