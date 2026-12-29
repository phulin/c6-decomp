#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Fallout { struct NuclearReactors; }

namespace GameCore::Cache::Game::Fallout {

using NuclearReactors = GameCore::Game::Fallout::NuclearReactors;

} // namespace GameCore::Cache::Game::Fallout

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

namespace GameCore::Cache::Game::Fallout {

using ReactorList = GameCore::Game::Fallout::ReactorList;

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Game::Fallout::EventStream { struct FalloutEntry; }
namespace GameCore::Cache::Game::Fallout::EventStream { struct ReactorEntry; }
namespace GameCore::Game::Fallout { class Manager; }

namespace GameCore::Cache::Game::Fallout {

class Manager {
    struct Values;
    struct Values {
        eastl::vector<GameCore::Game::Fallout::Instance, eastl::allocator> m_Plots;
        int m_damageOverride;
        GameCore::Cache::Game::Fallout::ReactorList m_aNuclearReactors;
    };
    const GameCore::Game::Fallout::Manager * m_pkParent;
    GameCore::Cache::Game::Fallout::Manager::Values m_kValues;
public:
    // XP2 declaration 0x27520d0
    Manager();
    // XP2 declaration 0x27520e0
    ~Manager();
    // XP2 declaration 0x27520f0
    void Initialize(const GameCore::Game::Fallout::Manager * pkParent);
    // XP2 declaration 0x2752110
    void Uninitialize();
    // XP2 declaration 0x2752100
    void Update(const GameCore::Game::Fallout::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2752190
    void UpdateFallout(const GameCore::Cache::Game::Fallout::EventStream::FalloutEntry & kEventEntry);
    // XP2 declaration 0x27521e0
    void UpdateReactor(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry & kEventEntry);
    // XP2 declaration 0x2752130
    static void Fill(const GameCore::Game::Fallout::Manager * pkFallout, GameCore::Cache::Game::Fallout::Manager::Values & kValues);
    // XP2 declaration 0x2752220
    int GetFalloutTurnsRemaining(int iPlotID);
    // XP2 declaration 0x2752250
    bool HasFallout(int iPlotID);
    // XP2 declaration 0x2752290
    bool GetFalloutPreventsWork(int iPlotID);
    // XP2 declaration 0x2786ab0
    int GetFalloutDamageOverride() const;
    // XP2 declaration 0x27522d0
    int GetReactorAge(int iPlotIndex);
    // XP2 declaration 0x2752330
    int GetReactorAge(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x27523e0
    int GetReactorAccidentThreshold(const GameCore::Cache::City::Instance * pkCity);
    // XP2 declaration 0x2812660
    int GetReactorCount() const;
    // XP2 declaration 0x2752560
    const GameCore::Cache::Game::Fallout::NuclearReactors * GetReactorByIndex(int iIndex) const;
};

inline int Manager::GetFalloutDamageOverride() const {
    return m_kValues.m_damageOverride;
}
}
namespace GameCore::Cache::Game::Fallout {
inline int Manager::GetReactorAge(int iPlotIndex) {
    if (iPlotIndex >= 0) {
        for (auto& m_kValuesm_aNuclearReactor : m_kValues.m_aNuclearReactors) {
            if (m_kValuesm_aNuclearReactor.iPlotIndex == iPlotIndex) return m_kValuesm_aNuclearReactor.iBuildingAge;
        }
    }
    return 0;
}
}
