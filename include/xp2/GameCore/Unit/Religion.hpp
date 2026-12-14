#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Religion {
public:
    // XP2 declaration 0x2c43e30
    Religion();
    // XP2 declaration 0x2c43e60
    ~Religion();
    // XP2 declaration 0x2c43fb0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    int m_iReligiousStrength;  // 0x8
    GameCore::ReligionTypes m_eReligionType;  // 0xc
    int m_iSpreadCharges;  // 0x10
    int m_iReligiousHealCharges;  // 0x14
    int m_iNWDeferredCharges;  // 0x18
    GameCore::YieldTypes m_eInitiationYield;  // 0x1c
    int m_iInitiationAmount;  // 0x20
    int m_iEvictPercent;  // 0x24
    int m_iForeignSpreadModifier;  // 0x28
    bool m_bConvertsBarbarians;  // 0x2c
    bool m_bNoForeignSpread;  // 0x2d
    bool m_bRelicUponDeath;  // 0x2e
    bool m_bLandVictorySpread;  // 0x2f
    int m_iLandVictorySpread;  // 0x30
    int m_iPlunderImprovementFaithYield;  // 0x34
    int m_iPlunderDistrictFaithYield;  // 0x38
    GameCore::RelicSource m_eRelicSource;  // 0x3c
    GameCore::Unit::InitiationYieldPopulationList m_aInitiationYieldPopulation;  // 0x40
};

} // namespace xp2::GameCore::Unit
