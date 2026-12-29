#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
namespace GameCore::Game::Fallout {
inline int Manager::GetReactorCount() const {
    return static_cast<int>(m_aNuclearReactors.size());
}
}
inline int GameCore::Game::Fallout::Manager::GetFalloutDamageOverride() const { return m_damageOverride.get(); }
namespace GameCore::Game::Fallout {
inline void Manager::SetFalloutDamageOverride(int newOverride) {
    m_damageOverride = newOverride;
}
}
namespace GameCore::Game::Fallout {
inline void Manager::UpdateNuclearReactorStatus() {
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        it->iBuildingAge = static_cast<int>(it->iBuildingAge + 1u);
}
}
namespace GameCore::Game::Fallout {
inline bool Manager::HasNuclearReactor(int plot) const {
    if (plot < 0) return false;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return true;
    return false;
}
}
namespace GameCore::Game::Fallout {
inline void Manager::SetReactorAccidentTurn(int plot, int turn) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex == plot) {
            it->iLastAccidentTurn = turn;
            return;
        }
    }
}
}
namespace GameCore::Game::Fallout {
inline int Manager::GetReactorAge(int plot) const {
    if (plot < 0) return 0;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return it->iBuildingAge;
    return 0;
}
}
