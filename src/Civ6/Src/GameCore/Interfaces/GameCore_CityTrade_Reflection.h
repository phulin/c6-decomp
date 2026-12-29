#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::CityTrade::Reflection {

struct Variants1 {
    ::Types::StaticArray<bool, 64> m_bActiveTradingPosts;
    ::Types::StaticArray<bool, 64> m_bInactiveTradingPosts;
};

} // namespace GameCore::CityTrade::Reflection

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::CityTrade::Reflection {

struct CityRouteInfo1 {
    GameCore::Player::CityID m_kOriginCity;
    GameCore::Player::CityID m_kDestinationCity;
    GameCore::Player::UnitID m_kTraderUnit;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axOriginYields;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axDestinationYields;
};

} // namespace GameCore::CityTrade::Reflection
