#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276aca0
void VictoryManager::Initialize(const GameCore::Game::VictoryManager* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x276acb0
void VictoryManager::Fill(const GameCore::Game::VictoryManager* pkGame, Values& kValues, bool) {
    pkGame->Fill(kValues.m_aTeamVictoryProgress);
}

// Linux XP2 RVA 0x276acd0
void VictoryManager::Update(const GameCore::Game::VictoryManager* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x276ad50
void VictoryManager::Update(const Values& kValues) { m_kValues = kValues; }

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

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"

namespace GameCore::Cache::Game {

GameEffects::RequirementSetReference VictoryManager::GetDefeatRequirements(DefeatTypes type, PlayerTypes owner) const {
    const auto index = GameCore::Types::GetIndex(type);
    if (index == DefeatTypes(-1)) return {};
    return GameCore::Game::GetInstance().GetVictoryManager().GetDefeatRequirements(index, owner);
}

GameEffects::RequirementSetReference VictoryManager::GetVictoryRequirements(VictoryTypes type, TeamTypes owner) const {
    const auto index = GameCore::Types::GetIndex(type);
    if (index == VictoryTypes(-1)) return {};
    return GameCore::Game::GetInstance().GetVictoryManager().GetVictoryRequirements(index, owner);
}

bool VictoryManager::GetVictoryProgress(TeamTypes team, VictoryTypes type, int& current, int& total) const {
    const auto index = GameCore::Types::GetIndex(type);
    if (index == VictoryTypes(-1)) return false;
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        const bool result = GameCore::Game::GetInstance().GetVictoryManager().GetVictoryProgress(team, index, current, total);
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    for (const auto& item : m_kValues.m_aTeamVictoryProgress) {
        if (std::get<0>(item) != team || std::get<1>(item) != index) continue;
        current = std::get<2>(item);
        total = std::get<3>(item);
        return true;
    }
    return false;
}

} // namespace GameCore::Cache::Game
#endif

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276acc0
void VictoryManager::Uninitialize() {}

// Linux XP2 RVA 0x276ad00
void VictoryManager::Check(const GameCore::Game::VictoryManager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game
