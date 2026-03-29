#pragma once
#include <cstddef>
#include <iostream>

using Entity = std::size_t;
using TypeId = std::size_t;

inline TypeId NextTypeId = 0;

template <typename T>
TypeId GetTypeId()
{
    static const size_t id = NextTypeId++;
    return id;
};
