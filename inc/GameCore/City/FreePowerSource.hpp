#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/FreePowerSourceTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::City {

struct FreePowerSource {
    GameCore::FixedPoint m_xAmount;
    GameCore::FreePowerSourceTypes m_eSource;
    int m_iNumUniqueSources;
    GameCore::PlotCoord m_kLocation;
    // XP2 declaration 0x28c0170
    FreePowerSource(GameCore::FixedPoint xAmount, GameCore::FreePowerSourceTypes eSource, int iNumUniqueSources, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x28c0a60
    FreePowerSource();
    // XP2 declaration 0x28c0500
    AutoVariableString toString() const;
};

} // namespace GameCore::City
