#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore::CityTrade::Reflection {

struct CityRouteInfo1 {
    GameCore::Player::CityID m_kOriginCity;
    GameCore::Player::CityID m_kDestinationCity;
    GameCore::Player::UnitID m_kTraderUnit;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axOriginYields;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_axDestinationYields;
};

} // namespace GameCore::CityTrade::Reflection
