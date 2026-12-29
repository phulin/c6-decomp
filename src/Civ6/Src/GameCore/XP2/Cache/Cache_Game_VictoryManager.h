#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"

namespace GameCore::Cache::Game {

using TeamVictoryProgress = GameCore::Game::VictoryProgressVector;

} // namespace GameCore::Cache::Game

namespace GameCore::Game { class VictoryManager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameCore::Cache::Game {

class VictoryManager {
public:
    struct Values;
    struct Values {
        GameCore::Cache::Game::TeamVictoryProgress m_aTeamVictoryProgress;
    };
protected:
    GameCore::Cache::Game::VictoryManager::Values m_kValues;
public:
    // XP2 declaration 0x276ac80
    VictoryManager();
    // XP2 declaration 0x276ac90
    ~VictoryManager();
    // XP2 declaration 0x276aca0
    void Initialize(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bInitializeChildObjects);
    // XP2 declaration 0x276acc0
    void Uninitialize();
    // XP2 declaration 0x276acd0
    void Update(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x276ad50
    void Update(const GameCore::Cache::Game::VictoryManager::Values & kValues);
    // XP2 declaration 0x276ad90
    bool IsDefeatEnabled(GameCore::DefeatTypes eDefeatType) const;
    // XP2 declaration 0x276ad60
    bool IsVictoryEnabled(GameCore::VictoryTypes eVictoryType) const;
    // XP2 declaration 0x276adc0
    GameCore::TeamTypes GetWinningTeam() const;
    // XP2 declaration 0x276ade0
    GameCore::VictoryTypes GetWinningVictoryType() const;
    // XP2 declaration 0x276ae00
    GameEffects::RequirementSetReference GetDefeatRequirements(GameCore::DefeatTypes eDefeatType, GameCore::PlayerTypes player) const;
    // XP2 declaration 0x276ae50
    GameEffects::RequirementSetReference GetVictoryRequirements(GameCore::VictoryTypes eVictoryType, GameCore::TeamTypes team) const;
    // XP2 declaration 0x276aea0
    bool GetVictoryProgress(GameCore::TeamTypes eTeam, GameCore::VictoryTypes eVictoryType, int & current, int & total) const;
    // XP2 declaration 0x276acb0
    static void Fill(const GameCore::Game::VictoryManager * pkGameVictoryManager, GameCore::Cache::Game::VictoryManager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x276ad00
    static void Check(const GameCore::Game::VictoryManager * pkGameVictoryManager, const GameCore::Cache::Game::VictoryManager::Values & kValues);
};

} // namespace GameCore::Cache::Game
