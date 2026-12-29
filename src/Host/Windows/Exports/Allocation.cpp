#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b260
void* CityCommands::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c7be70
void* CityOperations::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c85cd0
void* Game::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c86ef0
void* GameClimateManager::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c87ea0
void* GameCulture::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c881d0
void* GameEras::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c884d0
void* GameHistoryManager::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c88c80
void* GameStats::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c89320
void* GameTechs::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c89650
void* InfluenceMap::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c8ad50
void* MapFeature::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c8b540
void* MapImprovement::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c8c2d0
void* Player::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c8d7f0
void* PlayerCulturalIdentity::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c8f6a0
void* PlayerGovernors::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c90370
void* PlayerStats::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c93df0
void* UnitCommands::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c94290
void* UnitOperations::operator new(size_t bytes) { return Context::Allocate(bytes); }

// Linux XP2 RVA 0x2c85ce0
Game::Game(GameCore::Game::Instance* game)
    : m_pkGame(game), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c87eb0
GameCulture::GameCulture(const GameCore::Game::Culture& culture)
    : m_uiRefCount(1), m_pkGameCulture(&culture), m_pkCacheGameCulture(nullptr) {}

// Linux XP2 RVA 0x2c89370
GameTechs::GameTechs(const GameCore::Cache::Game::Techs& techs)
    : m_uiRefCount(1), m_pkGameTechs(nullptr), m_pkCacheGameTechs(&techs) {}

// Linux XP2 RVA 0x2c89660
InfluenceMap::InfluenceMap(GameCore::AI::InfluenceMap* map)
    : m_pkInfluenceMap(map), m_pkCacheInfluenceMap(nullptr), m_uiRefCount(1) {}

} // namespace GameCore::Exports
