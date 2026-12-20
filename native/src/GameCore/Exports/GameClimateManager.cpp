#include "GameCore/Exports/GameClimateManager.hpp"
#include "GameCore/Cache/Game/Climate/Manager.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Interfaces/StormData1.hpp"
#include "GameCore/StormID.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86f00
GameClimateManager::GameClimateManager(const GameCore::Game::Climate::Manager * live)
    : m_pkInstance(live), m_pkCacheInstance(nullptr) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86f80
GameClimateManager::~GameClimateManager() = default;

} // namespace GameCore::Exports
