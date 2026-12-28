#pragma once
#include "GameEffects/Requirements/PlotRequirement.hpp"
namespace GameEffects::Requirements {
inline bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}
}
