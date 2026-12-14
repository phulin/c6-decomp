#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::PlayerTreasury::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27f10a0
    Variants1();
    // XP2 declaration 0x27f10b0
    GameCore::PlayerTreasury::Reflection::Variants1 & operator=(const GameCore::PlayerTreasury::Reflection::Variants1 &);
private:
    GameCore::FixedPoint m_xGoldBalance;  // 0x0
    int m_iBuildingMaintenance;  // 0x4
    int m_iDistrictMaintenance;  // 0x8
    int m_iUnitMaintenance;  // 0xc
    int m_iUnitMaintenanceDiscountPerUnit;  // 0x10
    int m_iWMDMaintenance;  // 0x14
};

} // namespace xp2::GameCore::PlayerTreasury::Reflection
