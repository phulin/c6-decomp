#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class VictoryManager {
public:
    class Values;
    // XP2 declaration 0x276ac80
    VictoryManager();
    // XP2 declaration 0x276ac90
    ~VictoryManager();
    // XP2 declaration 0x276aca0
    void Initialize(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bInitializeChildObjects);
    // XP2 declaration 0x276acb0
    // DWARF: static void Fill(const GameCore::Game::VictoryManager * pkGameVictoryManager, GameCore::Cache::Game::VictoryManager::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::VictoryManager * pkGameVictoryManager, xp2::Type<"GameCore::Cache::Game::VictoryManager::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x276acc0
    void Uninitialize();
    // XP2 declaration 0x276acd0
    void Update(const GameCore::Game::VictoryManager * pkGameVictoryManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x276ad00
    // DWARF: static void Check(const GameCore::Game::VictoryManager * pkGameVictoryManager, const GameCore::Cache::Game::VictoryManager::Values & kValues);
    static void Check(const GameCore::Game::VictoryManager * pkGameVictoryManager, const xp2::Type<"GameCore::Cache::Game::VictoryManager::Values"> & kValues);
    // XP2 declaration 0x276ad50
    // DWARF: void Update(const GameCore::Cache::Game::VictoryManager::Values & kValues);
    void Update(const xp2::Type<"GameCore::Cache::Game::VictoryManager::Values"> & kValues);
    // XP2 declaration 0x276ad60
    bool IsVictoryEnabled(GameCore::VictoryTypes eVictoryType) const;
    // XP2 declaration 0x276ad90
    bool IsDefeatEnabled(GameCore::DefeatTypes eDefeatType) const;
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
private:
    xp2::Type<"GameCore::Cache::Game::VictoryManager::Values"> m_kValues;  // 0x0
};

class VictoryManager::Values {
public:
    // XP2 declaration 0x276af50
    Values();
    // XP2 declaration 0x276af60
    ~Values();
    // XP2 declaration 0x276af70
    VictoryManager::Values & operator=(const VictoryManager::Values &);
private:
    GameCore::Cache::Game::TeamVictoryProgress m_aTeamVictoryProgress;  // 0x0
};

} // namespace xp2::GameCore::Cache::Game
