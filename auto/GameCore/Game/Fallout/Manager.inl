#pragma once
#include "GameCore/Game/Fallout/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Manager.inl"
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
