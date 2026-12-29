#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
namespace GameCore::Cache::Game::Fallout {
inline int Manager::GetFalloutDamageOverride() const {
    return m_kValues.m_damageOverride;
}
}
namespace GameCore::Cache::Game::Fallout {
inline int Manager::GetReactorAge(int iPlotIndex) {
    if (iPlotIndex >= 0) {
        for (auto& m_kValuesm_aNuclearReactor : m_kValues.m_aNuclearReactors) {
            if (m_kValuesm_aNuclearReactor.iPlotIndex == iPlotIndex) return m_kValuesm_aNuclearReactor.iBuildingAge;
        }
    }
    return 0;
}
}
