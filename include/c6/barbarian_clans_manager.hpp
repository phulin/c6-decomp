#pragma once

#if 0 // XP2 scaffold
// GameCore::Barbarian::UniqueUnitClaimData
namespace GameCore::Barbarian {
class UniqueUnitClaimData {
public:
    // XP2 declaration 0x263d6b0
    UniqueUnitClaimData();
    GameCore::UnitTypes m_eUnitType;  // offset 0x0
    int m_iTribeIndex;  // offset 0x4
    int m_iTurnClaimed;  // offset 0x8
    // XP2 declaration 0x263c800
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold
