#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Reflection/Constants1.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Exports/Game.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86370
void Game::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86a20
void Game::FillCache(GameCore::Game::Reflection::Constants1 * pkData) const {
    pkData->m_eLocalPlayer = m_pkGame->GetLocalPlayer();
}

// Linux XP2 RVA 0x2c86850
int Game::GetCurrentPhase() const {
    if (m_pkGame) return m_pkGame->GetCurrentTurnPhase();
    return 0;
}

// Linux XP2 RVA 0x2c86940
const ::Data::TypedVariantMap & Game::GetDynamicProperties() const {
    if (m_pkGame) return m_pkGame->GetDynamicProperties();
    return m_pkCacheGame->GetProperties();
}

// Linux XP2 RVA 0x2c86920
int Game::GetEndTurn() const {
    if (m_pkGame) return m_pkGame->GetGameEndTurn();
    return m_pkCacheGame->GetGameEndTurn();
}

// Linux XP2 RVA 0x2c86380
GameCore::PlayerTypes Game::GetLocalPlayer() const {
    if (m_pkGame) return m_pkGame->GetLocalPlayer();
    return m_pkCacheGame->GetLocalPlayer();
}

// Linux XP2 RVA 0x2c868d0
int Game::GetMaxTurns() const {
    if (m_pkGame) return m_pkGame->GetMaxGameTurns();
    return m_pkCacheGame->GetMaxGameTurns();
}

// Linux XP2 RVA 0x2c85fe0
void Game::Initialize() {
    m_pkGame->Initialize();
}

// Linux XP2 RVA 0x2c867e0
bool Game::IsAiProcessing() const {
    if (m_pkGame) return m_pkGame->IsAiProcessing();
    return false;
}

// Linux XP2 RVA 0x2c86870
bool Game::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowStrategicCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c86890
bool Game::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) return m_pkGame->IsAllowTacticalCommands(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2c869f0
bool Game::NeedsTurnAdvance() const {
    return GameCore::Game::Processor::NeedsTurnAdvance();
}

// Linux XP2 RVA 0x2c86a60
bool Game::NeedsUpdate() const {
    return GameCore::Game::Processor::NeedsUpdate();
}

// Linux XP2 RVA 0x2c863a0
bool Game::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Player::Manager::GetInstance().ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2c85ff0
void Game::Uninitialize() {
    m_pkGame->Uninitialize();
}

// Linux XP2 RVA 0x2c862e0
void Game::Update() {
    m_pkGame->Update();
}

// Linux XP2 RVA 0x2c868b0
int Game::GetCurrentTurn() const {
    if (m_pkGame) return m_pkGame->GetCurrentGameTurn();
    return m_pkCacheGame->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2c86a00
uint32 Game::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) const {
    if (m_pkGame) return m_pkGame->GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
    return 0;
}

// Linux XP2 RVA 0x2c86820
bool Game::IsHumanFirstActivated() const {
    if (m_pkGame) return m_pkGame->IsHumanFirstActivated();
    return false;
}

// Linux XP2 RVA 0x2c86800
bool Game::IsTurnProcessing() const {
    if (m_pkGame) return m_pkGame->IsTurnProcessing();
    return false;
}

} // namespace GameCore::Exports
