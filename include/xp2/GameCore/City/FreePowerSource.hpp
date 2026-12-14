#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class FreePowerSource {
public:
    // XP2 declaration 0x28b6f50
    GameCore::City::FreePowerSource & operator=(const GameCore::City::FreePowerSource &);
    // XP2 declaration 0x28b7070
    FreePowerSource(const GameCore::City::FreePowerSource &);
    // XP2 declaration 0x28c0500
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x28c0bd0
    FreePowerSource(GameCore::City::FreePowerSource &&);
    // XP2 declaration 0x28c0c20
    GameCore::City::FreePowerSource & operator=(GameCore::City::FreePowerSource &&);
private:
    GameCore::FixedPoint m_xAmount;  // 0x0
    GameCore::FreePowerSourceTypes m_eSource;  // 0x4
    int m_iNumUniqueSources;  // 0x8
    GameCore::PlotCoord m_kLocation;  // 0xc
};

} // namespace xp2::GameCore::City
