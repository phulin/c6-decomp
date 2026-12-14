#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/UnitID.hpp"

#include "c6/fixed_point.hpp"
#include <EASTL/vector.h>

namespace GameCore::CityTrade::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x27185a0 0x2721640 0x2721790 0x2721960 0x2721a80 0x2721c10
class CityRouteInfo1 {
public:
    GameCore::Player::CityID m_kOriginCity;  // 0x0
    GameCore::Player::CityID m_kDestinationCity;  // 0x8
    GameCore::Player::UnitID m_kTraderUnit;  // 0x10
    eastl::vector<c6::FixedPointT<8>> m_axOriginYields;  // 0x18
    eastl::vector<c6::FixedPointT<8>> m_axDestinationYields;  // 0x38
};

} // namespace GameCore::CityTrade::Reflection
