#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameAsynch.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bd0
GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame)
    : m_pkGame(pkGame), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c10
GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame)
    : m_pkGame(nullptr), m_pkCacheGame(pkGame), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86cc0
void GameAsynch::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86eb0
unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c86ec0
unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bb0
void GameAsynch::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c86bc0
void * GameAsynch::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c86c60
void * GameAsynch::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameAsynch1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameAsynch1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameAsynch::~GameAsynch() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86d60
int GameAsynch::GetCurrentPhase() const {
    if (m_pkGame) return m_pkGame->GetCurrentTurnPhase();
    return 0;
}

// Linux XP2 RVA 0x2c86cd0
GameCore::PlayerTypes GameAsynch::GetLocalPlayer() const {
    if (m_pkGame) return m_pkGame->GetLocalPlayer();
    return m_pkCacheGame->GetLocalPlayer();
}

// Linux XP2 RVA 0x2c86cf0
bool GameAsynch::IsAiProcessing() const {
    if (m_pkGame) return m_pkGame->IsAiProcessing();
    return false;
}

// Linux XP2 RVA 0x2c86d80
bool GameAsynch::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowStrategicCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c86da0
bool GameAsynch::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowTacticalCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c86d30
bool GameAsynch::NeedsTurnAdvance() const {
    return GameCore::Game::Processor::NeedsTurnAdvance();
}

// Linux XP2 RVA 0x2c86e30
uint32 GameAsynch::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) const {
    if (m_pkGame) return m_pkGame->CountSeqHumanTurnsUntilPlayerTurn(playerID, onlyCountFinishedPlayers);
    return 0;
}

// Linux XP2 RVA 0x2c86e50
uint32 GameAsynch::GetBasePhaseTimeLimit() const {
    if (m_pkGame) return m_pkGame->GetBasePhaseTimeLimit();
    return 0;
}

// Linux XP2 RVA 0x2c86dc0
GameCore::PlayerTypes GameAsynch::GetFirstTurnActiveHuman() const {
    if (m_pkGame) return m_pkGame->GetPlayerManager().GetFirstTurnActiveHuman();
    return static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x2c86e10
uint32 GameAsynch::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    if (m_pkGame) return m_pkGame->GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
    return 0;
}

// Linux XP2 RVA 0x2c86d40
bool GameAsynch::IsHumanFirstActivated() const {
    if (m_pkGame) return m_pkGame->IsHumanFirstActivated();
    return false;
}

// Linux XP2 RVA 0x2c86d10
bool GameAsynch::IsTurnProcessing() const {
    if (m_pkGame) return m_pkGame->IsTurnProcessing();
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86df0
int GameAsynch::GetCurrentTurn() const {
    if (m_pkGame) return m_pkGame->GetCurrentGameTurn();
    return m_pkCacheGame->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2c86de0
GameCore::PlayerTypes GameAsynch::GetPlayerProcessingAutomation() const {
    return GameCore::Player::Processor::GetPlayerProcessingAutomation();
}

} // namespace GameCore::Exports
