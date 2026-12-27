#pragma once
#include "GameEffects/Requirements/PlotRequirement.hpp"
namespace GameEffects::Requirements {
inline bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}
}
namespace GameEffects::Requirements {
inline PlotRequirement::~PlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}
}
