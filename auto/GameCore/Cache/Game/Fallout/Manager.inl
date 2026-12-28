#pragma once
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
namespace GameCore::Cache::Game::Fallout {
inline int Manager::GetFalloutDamageOverride() const {
    return m_kValues.m_damageOverride;
}
}
