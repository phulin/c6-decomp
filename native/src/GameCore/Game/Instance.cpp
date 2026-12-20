#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Game/Instance.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2660bf0
// Linux XP2 RVA 0x2660a70
Instance::~Instance() {
    while (!m_kComponentRegistry.empty()) m_kComponentRegistry.pop_back();
}

// Linux XP2 RVA 0x26614e0
void Instance::InitializeComponents() {
    for (unsigned int i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->Initialize(this);
}

// Linux XP2 RVA 0x2661540
void Instance::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

// Linux XP2 RVA 0x2667800
GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2667a40
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2667a50
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x290d950
GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2d7b500
const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x1fcc330
GameCore::AI::GlobalAi & Instance::GetGlobalAi() {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x21043d0
const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x21043f0
bool Instance::HasGlobalAi() const {
    return m_pkGlobalAi != nullptr;
}

// Linux XP2 RVA 0x27a1060
const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    return *m_pkAnalysisManager;
}

// Linux XP2 RVA 0x2667830
GameCore::Analysis::Manager & Instance::EditAnalysisManager() {
    return *m_pkAnalysisManager;
}

// Linux XP2 RVA 0x2d7b4d0
const GameCore::Random & Instance::GetSyncRandom() const {
    return m_kSyncRandom.get();
}

// Linux XP2 RVA 0x28e8af0
GameCore::Random & Instance::GetSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x2662460
GameCore::Random & Instance::EditSyncRandom() {
    return m_kSyncRandom.edit();
}

// Linux XP2 RVA 0x2661cb0
bool Instance::IsTurnProcessing() const {
    return Game::Processor::IsTurnProcessing();
}

// Linux XP2 RVA 0x2661cc0
bool Instance::IsHumanFirstActivated() const {
    return Player::Processor::IsHumanFirstActivated();
}

// Linux XP2 RVA 0x2661cd0
int Instance::GetCurrentTurnPhase() const {
    return Phase::Processor::GetCurrentPhase();
}

// Linux XP2 RVA 0x2661d00
const char * Instance::GetCurrentTurnPhaseName() const {
    return Phase::Processor::GetPhaseName();
}

// Linux XP2 RVA 0x2661d20
const char * Instance::GetCurrentTurnSegmentName() const {
    return Phase::Processor::GetCurrentTurnSegmentName();
}

// Linux XP2 RVA 0x2661d10
GameCore::TurnSegmentTypes Instance::GetCurrentTurnSegment() const {
    return Phase::Processor::GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x2661ce0
bool Instance::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowStrategicCommands(ePlayer);
}

// Linux XP2 RVA 0x2661cf0
bool Instance::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowTacticalCommands(ePlayer);
}

// Linux XP2 RVA 0x2661dc0
uint32 Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    return Player::Processor::GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
}

// Linux XP2 RVA 0x2661dd0
uint32 Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    return Player::Processor::CountSeqHumanTurnsUntilPlayerTurn(playerID, onlyCountFinishedPlayers);
}

// Linux XP2 RVA 0x2661de0
uint32 Instance::GetBasePhaseTimeLimit() {
    return Phase::Processor::GetPhaseTimeLimit();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x1fe2220
GameCore::Map::Instance& GameCore::Game::Instance::GetMap() {
    return *m_pkMap;
}

// Linux XP2 RVA 0x2661530
bool GameCore::Game::Instance::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x2167500
bool GameCore::Game::Instance::IsUninitializing() const { return m_Uninitializing; }

// Linux XP2 RVA 0x2425200
int GameCore::Game::Instance::GetMaxGameTurns() const { return m_iMaxTurns.get(); }

// Linux XP2 RVA 0x1fe4810
int GameCore::Game::Instance::GetCurrentGameTurn() const { return m_iCurrentTurn.get(); }

// Linux XP2 RVA 0x281b720
bool GameCore::Game::Instance::IsPaused() const { return m_gamePaused.get(); }

// Linux XP2 RVA 0x2421a60
const ::Data::TypedVariantMap & GameCore::Game::Instance::GetDynamicProperties() const { return m_kProperties.get(); }

// Linux XP2 RVA 0x2661e40
void GameCore::Game::Instance::DoBeginTurn() {}

// Linux XP2 RVA 0x26614d0
void GameCore::Game::Instance::OnMapInitialized(GameCore::Map::Instance *) {}
