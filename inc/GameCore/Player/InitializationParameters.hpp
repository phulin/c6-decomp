#pragma once

#include "Libraries.hpp"

#include "GameCore/HandicapTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Player {

struct InitializationParameters {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::HandicapTypes m_eHandicap;
    bool m_bAlive;
    bool m_bIsScratch;
    bool m_bIsObserver;
    bool m_bIsCandidate;
    bool m_bSerialization;
    // XP2 declaration 0x263d8b0
    InitializationParameters();
};

} // namespace GameCore::Player
