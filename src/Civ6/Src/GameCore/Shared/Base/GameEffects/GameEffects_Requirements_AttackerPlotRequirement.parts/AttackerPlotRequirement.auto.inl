#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AttackerPlotRequirement.h"
namespace GameEffects::Requirements {
inline AttackerPlotRequirement::~AttackerPlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}
}
