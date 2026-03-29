#pragma once
#include <unordered_map>
#include <functional>
#include <queue>
#include "../TypeAlias.h"


class EventManager
{
public:
    size_t nextId{0};
    std::unordered_map<
        TypeId,
        std::vector<std::pair<size_t, std::function<void(const void*)>>>
    > callbackMap;

    std::queue<std::function<void()>> eventQueue;

    template <typename T>
    std::function<void()> Subscribe(std::function<void(const T&)> callback)
    {
        auto tId{GetTypeId<std::decay_t<T>>()};
        auto& list{callbackMap[tId]};
        auto id{nextId++};
        if (list.capacity() == 0)
        {
            list.reserve(5);
        }
        list.push_back({
            id,
            [callback](const void* evt)
            {
                callback(*static_cast<const T*>(evt));
            }
        });

        std::function<void()> unBind{
            [this,id]()
            {
                auto it{callbackMap.find(GetTypeId<std::decay_t<T>>())};
                if (it == callbackMap.end()) return;
                auto& list{it->second};
                list.erase(
                    std::remove_if(list.begin(), list.end(),
                                   [id](const auto& pair)
                                   {
                                       return pair.first == id;
                                   }),
                    list.end());
            }
        };
        return unBind;
    }

    template <typename T>
    void Trigger(const T& evt)
    {
        static_assert(!std::is_pointer_v<T>, "EventManager stores types not ptrs to types");
        // sanity check: trigger and pointers DO NOT MIX
        TypeId id{GetTypeId<std::decay_t<T>>()};
        auto it{callbackMap.find(id)};
        if (it != callbackMap.end())
        {
            for (auto& cb : it->second)
            {
                eventQueue.push([=]() { cb.second(&evt); });
                // cb.second(&evt);
            }
        }
    }

    void Digest();
    void Flush();
};
