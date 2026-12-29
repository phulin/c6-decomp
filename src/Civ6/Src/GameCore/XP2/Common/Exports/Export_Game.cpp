#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.parts/Game.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_Reflection.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameSummary.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameSummary.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameGreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameGreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameNationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameNationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IQuestsManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_QuestsManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ITradeManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_TradeManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGame.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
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

// The Windows build retrieves the component before allocating the wrapper.
template<class Wrapper, class Component>
static __attribute__((always_inline)) inline Wrapper* ExportComponent() {
#ifdef _WIN32
    auto& component = Component::Edit();
    return new Wrapper(&component);
#else
    return new Wrapper(&Component::Edit());
#endif
}

// Linux XP2 RVA 0x2c86410
const GameCore::Interfaces::IGameGreatPeople1 * Game::GetGreatPeople() const {
    return ExportComponent<GameGreatPeople, GameCore::Game::GreatPeople>();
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
    return ExportComponent<GameNationalParks, GameCore::Game::NationalParks>();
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
    return ExportComponent<QuestsManager, GameCore::Quests::Manager>();
}

// Linux XP2 RVA 0x2c86500
const GameCore::Interfaces::IGameReligion1 * Game::GetReligion() const {
    return ExportComponent<GameReligion, GameCore::Game::Religion>();
}

// Linux XP2 RVA 0x2c863c0
const GameCore::Interfaces::ITradeManager1 * Game::GetTradeManager() const {
    return ExportComponent<TradeManager, GameCore::Trade::Manager>();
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
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Types/Types_GUID.h"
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
