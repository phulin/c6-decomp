#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Game/Instance.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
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
    delete m_pkAnalysisManager;
    delete m_pkPlayers;
    delete m_pkMap;
    delete m_pkGlobalAi;
    delete m_pkVictoryManager;
    delete m_pkFixedParameters;
    delete m_pkGameSummary;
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

// Linux XP2 RVA 0x2661af0
GameCore::PlayerTypes Instance::GetLocalPlayer() const {
    return m_pkPlayers->GetLocalPlayer();
}

// Linux XP2 RVA 0x2661b00
GameCore::PlayerTypes Instance::GetLocalObserver() const {
    return m_pkPlayers->GetLocalObserver();
}

// Linux XP2 RVA 0x2661b10
bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2661ae0
GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b20
GameCore::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b30
const GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2667730
GameCore::Player::Manager & Instance::EditPlayerManager() {
    return *m_pkPlayers;
}

// Linux XP2 RVA 0x20e0670
GameCore::Player::Manager & Instance::GetPlayerManager() {
    return *m_pkPlayers;
}

// Linux XP2 RVA 0x24251c0
const GameCore::Player::Manager & Instance::GetPlayerManager() const {
    return *m_pkPlayers;
}

// Linux XP2 RVA 0x214f390
GameCore::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}

// Linux XP2 RVA 0x2425350
const GameCore::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}

// Linux XP2 RVA 0x20de950
const GameCore::Game::GlobalParameters & Instance::GetParameters() {
    return *m_pkFixedParameters;
}

// Linux XP2 RVA 0x21043e0
GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x1fe3900
GameCore::Game::Signals & Instance::GetSignals() {
    return *m_pkGameSignals;
}

// Linux XP2 RVA 0x26677f0
GameCore::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2003820
GameCore::Game::VictoryManager & Instance::GetVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x242a320
const GameCore::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2661d30
GameEffects::Instance * Instance::GetGameEffects() {
    return m_GameEffects.get();
}

// Linux XP2 RVA 0x2661d40
const GameEffects::Instance * Instance::GetGameEffects() const {
    return m_GameEffects.get();
}

// Linux XP2 RVA 0x2661590
const GameCore::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x2660e70
GameCore::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x289bdb0
bool Instance::IsGameStateLocked() const {
    return m_uiGameStateLock != 0;
}

// Linux XP2 RVA 0x2660620
const GameCore::Game::Instance & Instance::Get() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660630
GameCore::Game::Instance & Instance::Edit() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660640
bool Instance::IsInstanced() {
    return Context::Globals::GetGame() != nullptr;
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
