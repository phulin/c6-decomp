#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x276aca0
void VictoryManager::Initialize(const GameCore::Game::VictoryManager* pkGame, bool) { Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy); }

// Linux XP2 RVA 0x276acb0
void VictoryManager::Fill(const GameCore::Game::VictoryManager* pkGame, Values& kValues, bool) {
    pkGame->Fill(kValues.m_aTeamVictoryProgress);
}

// Linux XP2 RVA 0x276acd0
void VictoryManager::Update(const GameCore::Game::VictoryManager* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, ::GameCore::Cache::FullCopy);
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

namespace GameCore::Cache::Game {

GameEffects::RequirementSetReference VictoryManager::GetDefeatRequirements(DefeatTypes type, PlayerTypes owner) const {
    const auto eIndex = GameCore::Types::GetIndex(type);
    if (eIndex != DefeatTypes(-1)) {
        return GameCore::Game::GetInstance().GetVictoryManager().GetDefeatRequirements(eIndex, owner);
    }
    return nullptr;
}

GameEffects::RequirementSetReference VictoryManager::GetVictoryRequirements(VictoryTypes type, TeamTypes owner) const {
    const auto eIndex = GameCore::Types::GetIndex(type);
    if (eIndex != VictoryTypes(-1)) {
        return GameCore::Game::GetInstance().GetVictoryManager().GetVictoryRequirements(eIndex, owner);
    }
    return nullptr;
}

bool VictoryManager::GetVictoryProgress(TeamTypes team, VictoryTypes type, int& current, int& total) const {
    const auto eIndex = GameCore::Types::GetIndex(type);
    if (eIndex != VictoryTypes(-1)) {
        if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
            const bool bResult = GameCore::Game::GetInstance().GetVictoryManager().GetVictoryProgress(team, eIndex, current, total);
            GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
            return bResult;
        } else {
            for (const auto& cache : m_kValues.m_aTeamVictoryProgress) {
                if (std::get<0>(cache) == team && std::get<1>(cache) == eIndex) {
                    current = std::get<2>(cache);
                    total = std::get<3>(cache);
                    return true;
                }
            }
        }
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
    Fill(pkGame, kValues, ::GameCore::Cache::FullCopy);
}

} // namespace GameCore::Cache::Game
