#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.parts/GameHistoryManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"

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

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c886f0
unsigned int GameHistoryManager::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c884e0
GameHistoryManager::GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager) : m_GameHistoryManager(gameHistoryManager) {
#ifndef _MSC_VER
    const_cast<GameCore::Game::History::Manager &>(m_GameHistoryManager) = gameHistoryManager;
#endif
    m_uiRefCount = 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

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
