#pragma once
#include "GameEffects/Requirements/AttackerPlotRequirement.hpp"
namespace GameEffects::Requirements {
inline AttackerPlotRequirement::~AttackerPlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}
}
