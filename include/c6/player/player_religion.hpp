#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::BeliefYield
namespace GameCore::Player {
struct BeliefYield {
public:
    // XP2 declaration 0x2b62500
    BeliefYield();
    GameCore::BeliefYieldTypes m_eBeliefYield;  // offset 0x0
    GameCore::YieldTypes m_eYield;  // offset 0x4
    int m_iAmount;  // offset 0x8
    int m_iPerXItems;  // offset 0xc
    GameCore::DistrictTypes m_eDistrict;  // offset 0x10
    // XP2 declaration 0x2b627f0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ReligionBuildingYieldModifier
namespace GameCore::Player {
struct ReligionBuildingYieldModifier {
public:
    // XP2 declaration 0x2b62570
    ReligionBuildingYieldModifier();
    GameCore::YieldTypes m_eYield;  // offset 0x0
    int m_iMultiplier;  // offset 0x4
    bool m_bFounderOnly;  // offset 0x8
    // XP2 declaration 0x2b62850
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold
