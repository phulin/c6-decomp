#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameHistoryManager.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88580
void GameHistoryManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88520
void * GameHistoryManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c884e0
GameHistoryManager::GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager) : m_GameHistoryManager(gameHistoryManager) {
#ifndef _MSC_VER
    const_cast<GameCore::Game::History::Manager &>(m_GameHistoryManager) = gameHistoryManager;
#endif
    m_uiRefCount = 1;
}

inline bool GameHistoryManager::IsMajor(const GameCore::Game::History::Moment & moment) const {
    const auto & definitions = GameCore::Definitions::GetMomentDefinitions();
    const auto * definition = definitions.Find(static_cast<uint>(moment.GetType()));
    if (definition) return definition->GetInterestLevel() >= 2;
    return false;
}

int GameHistoryManager::GetMajorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const {
    int count = 0;
    for (const auto & moment : m_GameHistoryManager.GetMomentList()) {
        if (moment.GetActingPlayerID() == ePlayer && IsMajor(moment)) ++count;
    }
    return count;
}

int GameHistoryManager::GetMinorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const {
    int count = 0;
    for (const auto & moment : m_GameHistoryManager.GetMomentList()) {
        if (moment.GetActingPlayerID() == ePlayer && !IsMajor(moment)) ++count;
    }
    return count;
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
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

void GameHistoryManager::operator delete(void* p) { Context::Free(p); }

GameHistoryManager::~GameHistoryManager() = default;

// Linux XP2 RVA 0x2c884d0
void* GameHistoryManager::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
