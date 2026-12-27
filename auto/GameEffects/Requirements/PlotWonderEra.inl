#pragma once
#include "GameEffects/Requirements/PlotWonderEra.hpp"
namespace GameEffects::Requirements {
inline PlotWonderEra::~PlotWonderEra() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}
}
