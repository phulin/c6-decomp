#pragma once
#include "GameCore/Game/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
namespace GameCore::Game {
inline GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    return *m_pkGameSummary;
}
}
namespace GameCore::Game {
inline const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    return *m_pkGlobalAi;
}
}
namespace GameCore::Game {
inline bool Instance::HasGlobalAi() const {
    return m_pkGlobalAi != nullptr;
}
}
namespace GameCore::Game {
inline GameCore::Analysis::Manager & Instance::EditAnalysisManager() {
    return *m_pkAnalysisManager;
}
}
namespace GameCore::Game {
inline const GameCore::Random & Instance::GetSyncRandom() const {
    return m_kSyncRandom.get();
}
}
namespace GameCore::Game {
inline GameCore::Player::Manager & Instance::EditPlayerManager() {
    return *m_pkPlayers;
}
}
namespace GameCore::Game {
inline GameCore::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}
}
namespace GameCore::Game {
inline const GameCore::Game::GlobalParameters & Instance::GetParameters() {
    return *m_pkFixedParameters;
}
}
namespace GameCore::Game {
inline GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    return *m_pkGlobalAi;
}
}
namespace GameCore::Game {
inline GameCore::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline GameCore::Game::VictoryManager & Instance::GetVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline const GameCore::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Game {
inline bool Instance::IsGameStateLocked() const {
    return m_uiGameStateLock != 0;
}
}
inline GameCore::Map::Instance& GameCore::Game::Instance::GetMap() {
    return *m_pkMap;
}
inline bool GameCore::Game::Instance::IsUninitializing() const { return m_Uninitializing; }
inline int GameCore::Game::Instance::GetMaxGameTurns() const { return m_iMaxTurns.get(); }
inline bool GameCore::Game::Instance::IsPaused() const { return m_gamePaused.get(); }
inline const ::Data::TypedVariantMap & GameCore::Game::Instance::GetDynamicProperties() const { return m_kProperties.get(); }
namespace GameCore::Game {
inline GameCore::Game::GameID Instance::GetComponentID() const {
    return GameCore::Game::GameID(GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME);
}
}
namespace GameCore::Game {
inline const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    return *m_pkAnalysisManager;
}
}
namespace GameCore::Game {
inline const GameEffects::Instance * Instance::GetGameEffects() const {
    return m_GameEffects.get();
}
}
namespace GameCore::Game {
inline const GameCore::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}
}
inline void GameCore::Game::Instance::DoBeginTurn() {}
inline void GameCore::Game::Instance::OnMapInitialized(GameCore::Map::Instance *) {}
namespace GameCore::Game {
inline GameCore::IntRange Instance::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    return m_kSyncRandom.edit().Get(iNum, pszLog);
}
}
namespace GameCore::Game {
inline int Instance::GetNumPlayersAlive() const {
    int count = 0;
    for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        count += player->IsBarbarian();
    }
    return count;
}
}
namespace GameCore::Game {
inline void Instance::SetCurrentGameTurn(int iTurn) {
    CopyAssignment(m_iCurrentTurn, iTurn);
}
}
namespace GameCore::Game {
inline GameCore::Random::SeedType Instance::GetRandomSeed() const {
    return m_kSyncRandom.get().GetSeed();
}
}
namespace GameCore::Game {
inline void Instance::SetRandomSeed(GameCore::Random::SeedType newSeed) {
    m_kSyncRandom.edit().Reseed(newSeed);
}
}
