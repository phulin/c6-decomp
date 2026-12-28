#pragma once
#include "GameCore/Player/TourismLocation.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString TourismLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Plot Index: %d, Lifetime Tourism: %d", m_iPlotIndex, m_iLifetimeTourism);
    return text;
}
}
