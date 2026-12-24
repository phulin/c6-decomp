#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/EventStream/GameEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Game/VictoryManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/YieldMonitor/Functions.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27226c0
const GameCore::Cache::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}

// Linux XP2 RVA 0x27226e0
const GameCore::Cache::Player::Manager & Instance::GetPlayerManager() const {
    return m_kPlayerManager;
}

// Linux XP2 RVA 0x2722740
GameCore::Cache::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}

// Linux XP2 RVA 0x2722780
GameCore::Cache::Player::Manager & Instance::EditPlayerManager() {
    return m_kPlayerManager;
}

// Linux XP2 RVA 0x27247d0
int Instance::GetCurrentGameTurn() const {
    return m_kValues.m_kVariants.m_iCurrentTurn;
}

// Linux XP2 RVA 0x27292a0
GameCore::Cache::Emergency::Manager & Instance::EditEmergencyManager() {
    return m_kEmergencyManager;
}

// Linux XP2 RVA 0x2748d30
GameCore::Cache::Game::Economic::Manager & Instance::EditEconomicManager() {
    return m_kEconomicManager;
}

// Linux XP2 RVA 0x274d820
GameCore::Cache::Game::Eras & Instance::EditEras() {
    return m_kEras;
}

// Linux XP2 RVA 0x2753610
GameCore::Cache::Game::Fallout::Manager & Instance::EditFalloutManager() {
    return m_kFalloutManager;
}

// Linux XP2 RVA 0x2759580
GameCore::Cache::Game::GreatPeople & Instance::EditGreatPeople() {
    return m_kGreatPeople;
}

// Linux XP2 RVA 0x275c820
GameCore::Cache::Game::HeroesManager & Instance::EditHeroesManager() {
    return m_kHeroesManager;
}

// Linux XP2 RVA 0x27600b0
GameCore::Cache::Game::History::Manager & Instance::EditHistoryManager() {
    return m_kHistoryManager;
}

// Linux XP2 RVA 0x2763090
const GameCore::Cache::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27630a0
GameCore::Cache::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27633d0
void Instance::Uninitialize() {
    GameCore::YieldMonitor::EditInstance().Uninitialize();
    m_kPlayerManager.Uninitialize();
    m_kTradeManager.Uninitialize();
    m_kGreatPeople.Uninitialize();
    m_kQuestsManager.Uninitialize();
    m_kReligion.Uninitialize();
    m_kHistoryManager.Uninitialize();
    m_kEras.Uninitialize();
    m_pkMap->Uninitialize();
    m_kObjectPairing.Uninitialize();
    m_kGossipManager.Uninitialize();
    m_kFalloutManager.Uninitialize();
    m_kNationalParks.Uninitialize();
    m_pkVictoryManager->Uninitialize();
    m_kGameDiplomacy.Uninitialize();
    m_kEmergencyManager.Uninitialize();
    m_kTechs.Uninitialize();
    m_kCulture.Uninitialize();
    m_kHeroesManager.Uninitialize();
    m_kEconomicManager.Uninitialize();
    m_kBarbarianManager.Uninitialize();
    m_kProperties.Clear(nullptr);

    for (uint uiIndex = 0; uiIndex < GetComponentCount(); ++uiIndex) {
        EditComponentByIndex(uiIndex)->Uninitialize();
    }

    GameCore::Cache::Dispatcher::Uninitialize();
}

// Linux XP2 RVA 0x27657b0
GameCore::Cache::Game::NationalParks & Instance::EditNationalParks() {
    return m_kNationalParks;
}

// Linux XP2 RVA 0x27689a0
GameCore::Cache::Game::Religion & Instance::EditReligion() {
    return m_kReligion;
}

// Linux XP2 RVA 0x276b730
GameCore::Cache::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2788ac0
const GameCore::Cache::Trade::Manager & Instance::GetTradeManager() const {
    return m_kTradeManager;
}

// Linux XP2 RVA 0x2788d40
const GameCore::Cache::Game::GreatPeople & Instance::GetGreatPeople() const {
    return m_kGreatPeople;
}

// Linux XP2 RVA 0x2788fc0
const GameCore::Cache::Quests::Manager & Instance::GetQuestsManager() const {
    return m_kQuestsManager;
}

// Linux XP2 RVA 0x27894c0
const GameCore::Cache::Game::Fallout::Manager & Instance::GetFalloutManager() const {
    return m_kFalloutManager;
}

// Linux XP2 RVA 0x2789740
const GameCore::Cache::Game::HeroesManager & Instance::GetHeroesManager() const {
    return m_kHeroesManager;
}

// Linux XP2 RVA 0x27899c0
const GameCore::Cache::Game::Economic::Manager & Instance::GetEconomicManager() const {
    return m_kEconomicManager;
}

// Linux XP2 RVA 0x2789c40
const GameCore::Cache::Barbarian::Manager & Instance::GetBarbarianManager() const {
    return m_kBarbarianManager;
}

// Linux XP2 RVA 0x2789ec0
const GameCore::Cache::Game::NationalParks & Instance::GetNationalParks() const {
    return m_kNationalParks;
}

// Linux XP2 RVA 0x278a140
const GameCore::Cache::Game::Religion & Instance::GetReligion() const {
    return m_kReligion;
}

// Linux XP2 RVA 0x278a3c0
const GameCore::Cache::Game::DiplomaticRelations & Instance::GetGameDiplomacy() const {
    return m_kGameDiplomacy;
}

// Linux XP2 RVA 0x278a5a0
const GameCore::Cache::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x278a5b0
const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}

// Linux XP2 RVA 0x278a930
const GameCore::Cache::Game::Techs & Instance::GetTechs() const {
    return m_kTechs;
}

// Linux XP2 RVA 0x278ab90
const GameCore::Cache::Game::Culture & Instance::GetCulture() const {
    return m_kCulture;
}

// Linux XP2 RVA 0x278ad20
int Instance::GetMaxGameTurns() const {
    return m_kValues.m_kConstants.m_iMaxTurns;
}

// Linux XP2 RVA 0x278ad30
int Instance::GetGameEndTurn() const {
    return m_kValues.m_kConstants.m_iGameEndTurn;
}

// Linux XP2 RVA 0x27c5130
GameCore::Cache::ObjectPairing::Manager & Instance::EditObjectPairingManager() {
    return m_kObjectPairing;
}

// Linux XP2 RVA 0x280e2e0
const GameCore::Cache::Emergency::Manager & Instance::GetEmergencyManager() {
    return m_kEmergencyManager;
}

// Linux XP2 RVA 0x280e560
const GameCore::Cache::Game::History::Manager & Instance::GetHistoryManager() const {
    return m_kHistoryManager;
}

// Linux XP2 RVA 0x280e7c0
const GameCore::Cache::Game::Eras & Instance::GetEras() const {
    return m_kEras;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b60
const GameCore::Cache::Game::Instance & GetInstance() { return GameCore::Cache::Context::GetGame(); }

} // namespace GameCore::Cache::Game
