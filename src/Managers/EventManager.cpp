#include "EventManager.h"

void EventManager::Digest()
{
    while (!eventQueue.empty())
    {
        auto a = eventQueue.front();
        a();
        eventQueue.pop();
    }
}

void EventManager::Flush()
{
    while (!eventQueue.empty())
    {
        eventQueue.pop();
    }
}
