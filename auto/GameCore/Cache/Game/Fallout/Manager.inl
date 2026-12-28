#pragma once
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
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
