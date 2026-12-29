#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Autoplay {

class Manager {
    static int m_iTurns;
    static GameCore::PlayerTypes m_eLocalPlayerResumeAs;
    static GameCore::PlayerTypes m_eLocalObserveAs;
    static bool m_bActive;
    static bool m_bHasPendingStateChange;
    static bool m_bPendingState;
    static bool m_bDisableAssertsWhileActive;
    static bool m_bEndTurnSignaled;
public:
    // XP2 declaration 0x2824790
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2824810
    static void Uninitialize();
    // XP2 declaration 0x2824820
    static void SetTurns(int iTurns);
    // XP2 declaration 0x2ca07b0
    static int GetTurns();
    // XP2 declaration 0x2824860
    static void SetReturnAsPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2ca07c0
    static GameCore::PlayerTypes GetReturnAsPlayer();
    // XP2 declaration 0x2824870
    static void SetObserveAsPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2ca07d0
    static GameCore::PlayerTypes GetObserveAsPlayer();
    // XP2 declaration 0x2824880
    static void SetActive(bool bState);
    // XP2 declaration 0x2a26a20
    static bool IsActive();
    // XP2 declaration 0x28248f0
    static void SetDisableAssertsForAutoplay(bool bState);
    // XP2 declaration 0x2ca07e0
    static bool GetDisableAssertsForAutoplay();
    // XP2 declaration 0x28249b0
    static void Update();
    // XP2 declaration 0x2824910
    static void EndTurn();
    // XP2 declaration 0x2824c20
    static void OnPostGameInitialize(bool bWasLoad);
private:
    // XP2 declaration 0x2824a30
    static void CheckStateChange();
};

} // namespace GameCore::Game::Autoplay

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2ca07e0
inline bool Manager::GetDisableAssertsForAutoplay() {
    return m_bDisableAssertsWhileActive;
}

} // namespace GameCore::Game::Autoplay

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Game::Autoplay {
inline bool Manager::IsActive() { return m_bActive; }
}

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2ca07d0
inline GameCore::PlayerTypes Manager::GetObserveAsPlayer() {
    return m_eLocalObserveAs;
}

// Linux XP2 RVA 0x2ca07c0
inline GameCore::PlayerTypes Manager::GetReturnAsPlayer() {
    return m_eLocalPlayerResumeAs;
}

// Linux XP2 RVA 0x2ca07b0
inline int Manager::GetTurns() {
    return m_iTurns;
}

} // namespace GameCore::Game::Autoplay
