#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class Power {
public:
    // XP2 declaration 0x271d3a0
    const GameCore::City::FreePowerSourceList & GetFreePowerSources() const;
    // XP2 declaration 0x271d440
    const GameCore::City::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    // XP2 declaration 0x271d4e0
    const GameCore::City::RequiredPowerSourceList & GetRequiredPowerSources() const;
    // XP2 declaration 0x271d570
    const GameCore::City::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    // XP2 declaration 0x28b68f0
    GameCore::City::Power & operator=(const GameCore::City::Power &);
    // XP2 declaration 0x28be660
    ~Power();
    // XP2 declaration 0x28bed00
    GameCore::FixedPoint GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x28bf750
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::City::Instance>"> m_pCity;  // 0x0
    GameCore::FixedPoint m_xFreePower;  // 0x8
    GameCore::City::FreePowerSourceList m_vFreePowerSources;  // 0x10
    GameCore::FixedPoint m_xTemporaryPower;  // 0x30
    GameCore::City::TemporaryPowerSourceList m_vTemporaryPowerSources;  // 0x38
    GameCore::FixedPoint m_xRequiredPowerTotal;  // 0x58
    GameCore::FixedPoint m_xRequiredPowerFromModifiers;  // 0x5c
    GameCore::City::RequiredPowerSourceList m_vRequiredPowerSources;  // 0x60
    GameCore::City::GeneratedPowerSourceList m_vGeneratedPowerSources;  // 0x80
    bool m_bEverGeneratedPower;  // 0xa0
    int m_iTurnLastNotifiedNeedPower;  // 0xa4
    int m_iModifiedFreePower;  // 0xa8
};

} // namespace xp2::GameCore::City
