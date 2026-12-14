#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Autoplay {

class Manager {
public:
    // XP2 declaration 0x28248f0
    static void SetDisableAssertsForAutoplay(bool bState);
    // XP2 declaration 0x2a26a20
    static bool IsActive();
    // XP2 declaration 0x2ca07b0
    static int GetTurns();
    // XP2 declaration 0x2ca07c0
    static GameCore::PlayerTypes GetReturnAsPlayer();
    // XP2 declaration 0x2ca07d0
    static GameCore::PlayerTypes GetObserveAsPlayer();
    // XP2 declaration 0x2ca07e0
    static bool GetDisableAssertsForAutoplay();
private:
    int m_iTurns;
    GameCore::PlayerTypes m_eLocalPlayerResumeAs;
    GameCore::PlayerTypes m_eLocalObserveAs;
    bool m_bActive;
    bool m_bHasPendingStateChange;
    bool m_bPendingState;
    bool m_bDisableAssertsWhileActive;
    bool m_bEndTurnSignaled;
};

} // namespace xp2::GameCore::Game::Autoplay
