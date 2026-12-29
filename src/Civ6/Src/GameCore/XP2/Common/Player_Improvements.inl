#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Player {
inline uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}
}

namespace GameCore::Player {
inline const ImprovementPlotVec& Improvements::GetImprovementPlots() const {
    return m_aiImprovements.get();
}
}
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Player {
inline const GameCore::Player::Instance & Improvements::GetPlayer() const { return *m_pPlayer; }
}
