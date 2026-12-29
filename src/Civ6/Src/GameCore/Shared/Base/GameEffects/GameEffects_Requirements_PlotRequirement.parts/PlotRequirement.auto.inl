#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"
namespace GameEffects::Requirements {
inline bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}
}
