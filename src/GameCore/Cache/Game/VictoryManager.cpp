#include "auto/GameCore/Game/Instance.inl"
#include "GameCore/TeamTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/VictoryTypes.hpp"
#include "GameCore/DefeatTypes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Cache/Game/VictoryManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "au/GameCore/Cache/Game/VictoryManager.cpp.h"

namespace GameCore::Cache::Game {



// Linux XP2 RVA 0x276aca0
void VictoryManager::Initialize(const GameCore::Game::VictoryManager* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x276acb0
void VictoryManager::Fill(const GameCore::Game::VictoryManager* pkGame, Values& kValues, bool) {
    pkGame->Fill(kValues.m_aTeamVictoryProgress);
}

// Linux XP2 RVA 0x276acc0
void VictoryManager::Uninitialize() {}

// Linux XP2 RVA 0x276acd0
void VictoryManager::Update(const GameCore::Game::VictoryManager* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x276ad00
void VictoryManager::Check(const GameCore::Game::VictoryManager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x276ad50
void VictoryManager::Update(const Values& kValues) { m_kValues = kValues; }

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
VictoryManager::VictoryManager() = default;
}

namespace GameCore::Cache::Game {
VictoryManager::~VictoryManager() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276adc0
GameCore::TeamTypes VictoryManager::GetWinningTeam() const {
    return GameCore::Game::GetInstance().GetVictoryManager().GetWinningTeam();
}

// Linux XP2 RVA 0x276ade0
GameCore::VictoryTypes VictoryManager::GetWinningVictoryType() const {
    return GameCore::Game::GetInstance().GetVictoryManager().GetWinningVictoryType();
}

// Linux XP2 RVA 0x276ad90
bool VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes eDefeatType) const {
    const auto index = GameCore::Types::GetIndex(eDefeatType);
    if (index != static_cast<GameCore::DefeatTypes>(-1)) {
        auto& victoryManager = GameCore::Game::GetInstance().GetVictoryManager();
        return victoryManager.IsDefeatEnabled(index);
    }
    return false;
}

// Linux XP2 RVA 0x276ad60
bool VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes eVictoryType) const {
    const auto index = GameCore::Types::GetIndex(eVictoryType);
    if (index != static_cast<GameCore::VictoryTypes>(-1)) {
        auto& victoryManager = GameCore::Game::GetInstance().GetVictoryManager();
        return victoryManager.IsVictoryEnabled(index);
    }
    return false;
}

} // namespace GameCore::Cache::Game
