#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::City {
inline FreePowerSource::FreePowerSource(GameCore::FixedPoint xAmount, GameCore::FreePowerSourceTypes eSource, int iNumUniqueSources, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_iNumUniqueSources(iNumUniqueSources), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline FreePowerSource::FreePowerSource()
    : FreePowerSource(FixedPoint(0), FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE, 0, PlotCoord()) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString FreePowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_iNumUniqueSources=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_iNumUniqueSources, m_kLocation.x, m_kLocation.y);
    return text;
}
}
