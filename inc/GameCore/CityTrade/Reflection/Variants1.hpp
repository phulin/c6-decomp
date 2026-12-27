#pragma once

#include "Libraries.hpp"

#include "Types/StaticArray.hpp"

namespace GameCore::CityTrade::Reflection {

struct Variants1 {
    ::Types::StaticArray<bool, 64> m_bActiveTradingPosts;
    ::Types::StaticArray<bool, 64> m_bInactiveTradingPosts;
};

} // namespace GameCore::CityTrade::Reflection
