#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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
namespace GameCore::Configuration::Game {
inline bool Instance::IsTeamInUse(GameCore::TeamTypes team) const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsParticipant() && player.GetTeam() == team) return true;
    }
    return false;
}
}
namespace GameCore::Configuration::Game {
inline const Instance::MapType& Instance::GetRootValues() const {
    return *m_pkRootVariants;
}
}
