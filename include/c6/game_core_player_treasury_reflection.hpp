#pragma once

#if 0 // XP2 scaffold
// GameCore::PlayerTreasury::Reflection::Variants1
namespace GameCore::PlayerTreasury::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27f10a0
    Variants1();
    // XP2 declaration 0x27f10b0
    GameCore::PlayerTreasury::Reflection::Variants1 & operator=(const GameCore::PlayerTreasury::Reflection::Variants1 &);
    GameCore::FixedPoint m_xGoldBalance;  // offset 0x0
    int m_iBuildingMaintenance;  // offset 0x4
    int m_iDistrictMaintenance;  // offset 0x8
    int m_iUnitMaintenance;  // offset 0xc
    int m_iUnitMaintenanceDiscountPerUnit;  // offset 0x10
    int m_iWMDMaintenance;  // offset 0x14
};
}
#endif // XP2 scaffold
