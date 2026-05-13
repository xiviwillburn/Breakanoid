#pragma once
#include <list>
#include <memory>

#include "../States/State.h"

class StateManager
{
public:
    std::list<std::unique_ptr<State>> stateStack{};

    template <typename S, typename... Args>
    void PushState(Args&&... args)
    {
        std::unique_ptr<S> state = std::make_unique<S>(std::forward<Args>(args)...);
        stateStack.push_back(std::move(state));
        stateStack.back()->Init();
    }

    void Update() noexcept;
    bool IsActive() noexcept;
    bool wantsToGoBack{false};
    bool quit{false};
};
