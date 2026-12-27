#pragma once
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/Instance.hpp"
inline const GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::GetPlayers() const { return m_aPlayerConfigurations; }
inline const GameCore::Configuration::Game::PlayerList & GameCore::Configuration::Game::Instance::GetParticipants() const { return m_aParticipants; }
inline GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::EditMapConfiguration() { return m_kMapConfiguration; }
namespace GameCore::Configuration::Game {
inline Instance::MapType& Instance::EditGameValues() {
    return *m_pkGameVariants;
}
}
namespace GameCore::Configuration::Game {
inline Instance::MapType& Instance::EditRootValues() {
    return *m_pkRootVariants;
}
}
