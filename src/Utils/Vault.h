#pragma once
#include <vector>
#include "../TypeAlias.h"


template <typename T>
struct Vault
{
    std::vector<T> components;
    std::vector<Entity> entities;
    std::vector<int> entityToComponent;

    void Init(int maxSize)
    {
        components.reserve(maxSize);
        entities.reserve(maxSize);
        entityToComponent.resize(maxSize, -1);
    }

    void Add(Entity e, T value)
    {
        if (e >= entityToComponent.size())
        {
            entityToComponent.resize(e + 1, -1);
        }
        entityToComponent[e] = components.size();
        components.push_back(value);
        entities.push_back(e);
    }

    T* Get(Entity e)
    {
        if (e >= entityToComponent.size())
        {
            return nullptr;
        }
        int i = entityToComponent[e];
        if (i != -1)
        {
            return &components[i];
        }
        return nullptr;
    }

    bool Contains(Entity e)
    {
        return e < entityToComponent.size() && entityToComponent[e] != -1;
    }

    void Reset()
    {
        components.clear();
        entities.clear();
        std::fill(entityToComponent.begin(), entityToComponent.end(), -1);
    }

    void Clear()
    {
        components.clear();
        entities.clear();
        entityToComponent.clear();
    }

    void Remove(Entity e)
    {
        if (e >= entityToComponent.size())
        {
            return;
        }
        int i = entityToComponent[e];
        int last = components.size() - 1;

        components[i] = std::move(components[last]);
        entities[i] = entities[last];

        entityToComponent[entities[i]] = i;

        components.pop_back();
        entities.pop_back();
        entityToComponent[e] = -1;
    }
};
