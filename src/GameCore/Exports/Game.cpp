#include "auto/GameCore/Exports/Game.inl"
#include "GameCore/Game/Reflection/Variants1.hpp"
#include "GameCore/Game/Functions.hpp"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IGameClimateManager1.hpp"
#include "GameCore/Exports/GameClimateManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Interfaces/IGameEras1.hpp"
#include "GameCore/Exports/GameEras.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Interfaces/IGameHistoryManager1.hpp"
#include "GameCore/Exports/GameHistoryManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Interfaces/IGameStats1.hpp"
#include "GameCore/Exports/GameStats.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Interfaces/IGameTechs1.hpp"
#include "GameCore/Exports/GameTechs.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Interfaces/IGameCulture1.hpp"
#include "GameCore/Exports/GameCulture.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Cache/Game/Climate/Manager.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "auto/GameCore/Game/Instance.inl"
#include "GameCore/Interfaces/IGameSummary1.hpp"
#include "GameCore/Exports/GameSummary.hpp"
#include "GameCore/Interfaces/IGameGreatPeople1.hpp"
#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Interfaces/IMap1.hpp"
#include "GameCore/Exports/Map.hpp"
#include "GameCore/Interfaces/IGameNationalParks1.hpp"
#include "GameCore/Exports/GameNationalParks.hpp"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "GameCore/Game/InstancePlayers.inl"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Interfaces/IQuestsManager1.hpp"
#include "GameCore/Exports/QuestsManager.hpp"
#include "GameCore/Interfaces/IGameReligion1.hpp"
#include "GameCore/Exports/GameReligion.hpp"
#include "GameCore/Interfaces/ITradeManager1.hpp"
#include "GameCore/Exports/TradeManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Functions.hpp"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/IGame1.hpp"
#include "GameCore/Player/Processor.hpp"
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
#include "au/GameCore/Exports/Game.cpp.h"

namespace GameCore::Exports {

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

// Linux XP2 RVA 0x2c85ff0
void Game::Uninitialize() {
    m_pkGame->Uninitialize();
}

// Linux XP2 RVA 0x2c862e0
void Game::Update() {
    m_pkGame->Update();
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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86370
void Game::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86010
const GameCore::Interfaces::ICvUnknown * Game::GetComponent(::Types::GUID guidInterface) const {
    if (m_pkGame != nullptr) {
        if (guidInterface == GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()) return new GameCore::Exports::GameClimateManager(&GameCore::Game::Climate::Manager::Get());
        if (guidInterface == GameCore::Interfaces::IGameEras1::GetInterfaceId()) return new GameCore::Exports::GameEras(GameCore::Game::Eras::Get());
        if (guidInterface == GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()) return new GameCore::Exports::GameHistoryManager(GameCore::Game::History::Manager::Get());
        if (guidInterface == GameCore::Interfaces::IGameStats1::GetInterfaceId()) return new GameCore::Exports::GameStats(GameCore::Game::Stats::Get());
        if (guidInterface == GameCore::Interfaces::IGameTechs1::GetInterfaceId()) return new GameCore::Exports::GameTechs(GameCore::Game::Techs::Get());
        if (guidInterface == GameCore::Interfaces::IGameCulture1::GetInterfaceId()) return new GameCore::Exports::GameCulture(GameCore::Game::Culture::Get());
        return nullptr;
    }
    if (m_pkCacheGame != nullptr) {
        if (guidInterface == GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()) return new GameCore::Exports::GameClimateManager(&GameCore::Cache::Game::Climate::Manager::Get());
        if (guidInterface == GameCore::Interfaces::IGameTechs1::GetInterfaceId()) return new GameCore::Exports::GameTechs(m_pkCacheGame->GetTechs());
        if (guidInterface == GameCore::Interfaces::IGameCulture1::GetInterfaceId()) return new GameCore::Exports::GameCulture(m_pkCacheGame->GetCulture());
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c86740
GameCore::Interfaces::IGameSummary1 * Game::GetGameSummary() {
    if (m_pkGame) return new GameCore::Exports::GameSummary(&m_pkGame->GetGameSummary());
    return nullptr;
}

// Linux XP2 RVA 0x2c86790
const GameCore::Interfaces::IGameSummary1 * Game::GetGameSummary() const {
    if (m_pkGame) return new GameCore::Exports::GameSummary(&m_pkGame->GetGameSummary());
    return nullptr;
}

// Linux XP2 RVA 0x2c86410
const GameCore::Interfaces::IGameGreatPeople1 * Game::GetGreatPeople() const {
    return new GameCore::Exports::GameGreatPeople(&GameCore::Game::GreatPeople::Edit());
}

// Linux XP2 RVA 0x2c86550
GameCore::Interfaces::IMap1 * Game::GetMap() {
    if (m_pkGame) return new GameCore::Exports::Map(&m_pkGame->GetMap());
    return nullptr;
}

// Linux XP2 RVA 0x2c865a0
const GameCore::Interfaces::IMap1 * Game::GetMap() const {
    if (m_pkGame) return new GameCore::Exports::Map(&m_pkGame->GetMap());
    return new GameCore::Exports::Map(&m_pkCacheGame->GetMap());
}

// Linux XP2 RVA 0x2c86460
const GameCore::Interfaces::IGameNationalParks1 * Game::GetNationalParks() const {
    return new GameCore::Exports::GameNationalParks(&GameCore::Game::NationalParks::Edit());
}

// Linux XP2 RVA 0x2c86690
const GameCore::Interfaces::IPlayer1 * Game::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    if (m_pkGame) {
        auto& playerManager = m_pkGame->GetPlayerManager();
        if (playerManager.IsValid(ePlayer)) return new GameCore::Exports::Player(&playerManager.GetPlayer(ePlayer));
        return nullptr;
    }
    auto& playerManager2 = m_pkCacheGame->GetPlayerManager();
    if (playerManager2.IsValid(ePlayer)) return new GameCore::Exports::Player(&playerManager2.GetPlayer(ePlayer));
    return nullptr;
}

// Linux XP2 RVA 0x2c86620
GameCore::Interfaces::IPlayer1 * Game::GetPlayer(GameCore::PlayerTypes ePlayer) {
    auto& playerManager = m_pkGame->GetPlayerManager();
    if (playerManager.IsValid(ePlayer)) return new GameCore::Exports::Player(&playerManager.GetPlayer(ePlayer));
    return nullptr;
}

// Linux XP2 RVA 0x2c864b0
const GameCore::Interfaces::IQuestsManager1 * Game::GetQuestsManager() const {
    return new GameCore::Exports::QuestsManager(&GameCore::Quests::Manager::Edit());
}

// Linux XP2 RVA 0x2c86500
const GameCore::Interfaces::IGameReligion1 * Game::GetReligion() const {
    return new GameCore::Exports::GameReligion(&GameCore::Game::Religion::Edit());
}

// Linux XP2 RVA 0x2c863c0
const GameCore::Interfaces::ITradeManager1 * Game::GetTradeManager() const {
    return new GameCore::Exports::TradeManager(&GameCore::Trade::Manager::Edit());
}

// Linux XP2 RVA 0x2c863a0
bool Game::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Player::Manager::GetInstance().ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2c85dc0
void * Game::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGame1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    if (guidInterface == GameCore::Interfaces::IGameEras1::GetInterfaceId()) {
        if (m_pkGame != nullptr) return new GameCore::Exports::GameEras(GameCore::Game::Eras::Get());
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IGameHistoryManager1::GetInterfaceId()) {
        if (m_pkGame != nullptr) return new GameCore::Exports::GameHistoryManager(GameCore::Game::History::Manager::Get());
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IGameStats1::GetInterfaceId()) {
        if (m_pkGame != nullptr) return new GameCore::Exports::GameStats(GameCore::Game::Stats::Get());
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IGameTechs1::GetInterfaceId()) {
        if (m_pkGame != nullptr) return new GameCore::Exports::GameTechs(GameCore::Game::Techs::Get());
        return nullptr;
    }
    if (guidInterface == GameCore::Interfaces::IGameCulture1::GetInterfaceId() && m_pkGame != nullptr) return new GameCore::Exports::GameCulture(GameCore::Game::Culture::Get());
    return nullptr;
}

// Linux XP2 RVA 0x2c868f0
void Game::SetMaxTurns(int iMaxTurns) {
    if (m_pkGame) CopyAssignment<int, FAutoVariable<int, GameCore::Game::Instance> >(m_pkGame->m_iMaxTurns, iMaxTurns);
}

// Linux XP2 RVA 0x2c868b0
int Game::GetCurrentTurn() const {
    if (m_pkGame) return m_pkGame->GetCurrentGameTurn();
    return m_pkCacheGame->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2c86840
GameCore::PlayerTypes Game::GetPlayerProcessingAutomation() const {
    return GameCore::Player::Processor::GetPlayerProcessingAutomation();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85d40
Game::Game(const GameCore::Cache::Game::Instance * pkGame) {
    m_pkGame = nullptr;
    m_pkCacheGame = pkGame;
    m_uiRefCount = 1;
}

// Linux XP2 RVA 0x2c86ab0
unsigned int Game::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c862f0
void Game::InitializeCache(bool bInitailizeChildObjects) {
    if (m_pkCacheGame) const_cast<GameCore::Cache::Game::Instance *>(m_pkCacheGame)->Initialize(GameCore::Context::Globals::GetGame(), bInitailizeChildObjects);
}

// Linux XP2 RVA 0x2c86320
void Game::UninitializeCache() {
    if (m_pkCacheGame) const_cast<GameCore::Cache::Game::Instance *>(m_pkCacheGame)->Uninitialize();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86330
void Game::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    if (m_pkCacheGame) const_cast<GameCore::Cache::Game::Instance*>(m_pkCacheGame)->Update(GameCore::Context::Globals::GetGame(), bUpdateChildObjects, bSyncCheck);
}

} // namespace GameCore::Exports

#ifdef _MSC_VER
#include "Data/TypedVariantMap.hpp"
#include "Types/GUID.hpp"
namespace GameCore::Exports {

// Windows XP2 0x59eda0 exposes no editable component through this interface.
Interfaces::ICvUnknown* Game::EditComponent(::Types::GUID) {
    return nullptr;
}

::Data::TypedVariantMap& Game::EditDynamicProperties() {
    if (m_pkGame) return m_pkGame->EditDynamicProperties();
    static ::Data::TypedVariantMap empty;
    return empty;
}

void Game::FillCache(GameCore::Game::Reflection::Variants1* data, bool) const {
    data->m_iCurrentTurn = m_pkGame->GetCurrentGameTurn();
}

} // namespace GameCore::Exports
#endif
