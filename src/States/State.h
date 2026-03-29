#pragma once
class State
{
public:
    State() = default;
    virtual ~State() = default;
    virtual void Init() = 0;
    virtual void Run() = 0;
    virtual void Resume() = 0;
    virtual void Exit() = 0;
    virtual bool IsRunning() = 0;
    virtual bool IsSoftState() = 0;
};
