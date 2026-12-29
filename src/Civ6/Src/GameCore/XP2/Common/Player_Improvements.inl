#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Player {
inline uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}
}
namespace GameCore::Player {
inline void Improvements::Reset() {
    m_aiImprovements.edit().clear();
    m_uiImprovementArraySize = 0u;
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
namespace GameCore::Player {
inline bool Improvements::OwnsImprovementAtPlot(int iPlotID) const {
    const auto& plots = m_aiImprovements.get();
    for (size_t i = 0; i < plots.size(); ++i) {
        if (plots[i] == iPlotID) return true;
    }
    return false;
}
}
