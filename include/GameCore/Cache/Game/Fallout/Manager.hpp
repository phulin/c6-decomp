#pragma once

#include "xp2/types.hpp"

#include "c6/world/fallout.hpp"
#include <EASTL/vector.h>

namespace GameCore::Cache::Game::Fallout {

class Manager {
public:
    class Values;
    // XP2 declaration 0x27520d0
    Manager();
    // XP2 declaration 0x27520e0
    ~Manager();
    // XP2 declaration 0x27520f0
    void Initialize(const GameCore::Game::Fallout::Manager * pkParent);
    // XP2 declaration 0x2752100
    void Update(const GameCore::Game::Fallout::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2752110
    void Uninitialize();
    // XP2 declaration 0x2752130
    // DWARF: static void Fill(const GameCore::Game::Fallout::Manager * pkFallout, GameCore::Cache::Game::Fallout::Manager::Values & kValues);
    static void Fill(const GameCore::Game::Fallout::Manager * pkFallout, xp2::Type<"GameCore::Cache::Game::Fallout::Manager::Values"> & kValues);
    // XP2 declaration 0x2752190
    void UpdateFallout(const GameCore::Cache::Game::Fallout::EventStream::FalloutEntry & kEventEntry);
    // XP2 declaration 0x27521e0
    void UpdateReactor(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry & kEventEntry);
    // XP2 declaration 0x2752220
    int GetFalloutTurnsRemaining(int iPlotID);
    // XP2 declaration 0x2752250
    bool HasFallout(int iPlotID);
    // XP2 declaration 0x2752290
    bool GetFalloutPreventsWork(int iPlotID);
    // XP2 declaration 0x27522d0
    int GetReactorAge(int iPlotIndex);
    // XP2 declaration 0x2752330
    int GetReactorAge(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x27523e0
    int GetReactorAccidentThreshold(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2752560
    const GameCore::Cache::Game::Fallout::NuclearReactors * GetReactorByIndex(int iIndex) const;
    // XP2 declaration 0x2786ab0
    int GetFalloutDamageOverride() const;
    // XP2 declaration 0x2812660
    int GetReactorCount() const;
private:
    const GameCore::Game::Fallout::Manager * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::Game::Fallout::Manager::Values"> m_kValues;  // 0x8
};

class Manager::Values {
public:
    // XP2 declaration 0x2752590
    Values();
    // XP2 declaration 0x27525c0
    ~Values();
private:
    eastl::vector<GameCore::Game::Fallout::Instance> m_Plots;  // 0x0
    int m_damageOverride;  // 0x20
    GameCore::Cache::Game::Fallout::ReactorList m_aNuclearReactors;  // 0x28
};

} // namespace GameCore::Cache::Game::Fallout
