#pragma once
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Manager & Instance::GetPlayerManager() const {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Manager & Instance::EditPlayerManager() {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.GetPlayer(ePlayer);
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerManager.EditPlayer(ePlayer);
}
}
