#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Manager & Instance::GetPlayerManager() const {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Manager & Instance::EditPlayerManager() {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.GetPlayer(ePlayer);
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerManager.EditPlayer(ePlayer);
}
}
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
namespace GameCore::Cache::Game {
inline GameCore::Cache::Emergency::Manager & Instance::EditEmergencyManager() {
    return m_kEmergencyManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Economic::Manager & Instance::EditEconomicManager() {
    return m_kEconomicManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Eras & Instance::EditEras() {
    return m_kEras;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Fallout::Manager & Instance::EditFalloutManager() {
    return m_kFalloutManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::GreatPeople & Instance::EditGreatPeople() {
    return m_kGreatPeople;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::HeroesManager & Instance::EditHeroesManager() {
    return m_kHeroesManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::History::Manager & Instance::EditHistoryManager() {
    return m_kHistoryManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::NationalParks & Instance::EditNationalParks() {
    return m_kNationalParks;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Religion & Instance::EditReligion() {
    return m_kReligion;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Trade::Manager & Instance::GetTradeManager() const {
    return m_kTradeManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::GreatPeople & Instance::GetGreatPeople() const {
    return m_kGreatPeople;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Quests::Manager & Instance::GetQuestsManager() const {
    return m_kQuestsManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Fallout::Manager & Instance::GetFalloutManager() const {
    return m_kFalloutManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::HeroesManager & Instance::GetHeroesManager() const {
    return m_kHeroesManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Economic::Manager & Instance::GetEconomicManager() const {
    return m_kEconomicManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Barbarian::Manager & Instance::GetBarbarianManager() const {
    return m_kBarbarianManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::NationalParks & Instance::GetNationalParks() const {
    return m_kNationalParks;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Religion & Instance::GetReligion() const {
    return m_kReligion;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::DiplomaticRelations & Instance::GetGameDiplomacy() const {
    return m_kGameDiplomacy;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Cache::Game {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Techs & Instance::GetTechs() const {
    return m_kTechs;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Culture & Instance::GetCulture() const {
    return m_kCulture;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::ObjectPairing::Manager & Instance::EditObjectPairingManager() {
    return m_kObjectPairing;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Emergency::Manager & Instance::GetEmergencyManager() {
    return m_kEmergencyManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::History::Manager & Instance::GetHistoryManager() const {
    return m_kHistoryManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Eras & Instance::GetEras() const {
    return m_kEras;
}
}
namespace GameCore::Cache::Game {
inline GameCore::PlayerTypes Instance::GetLocalPlayer() const { return m_kPlayerManager.GetLocalPlayer(); }
}
namespace GameCore::Cache::Game {
inline GameCore::PlayerTypes Instance::GetLocalObserver() const { return m_kPlayerManager.GetLocalObserver(); }
}
namespace GameCore::Cache::Game {
inline bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.ObserverCanSeePlayer(ePlayer);
}
}
