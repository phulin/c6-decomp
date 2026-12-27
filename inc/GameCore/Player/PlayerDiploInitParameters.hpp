#pragma once

#include "Libraries.hpp"

namespace GameCore::Player {

struct PlayerDiploInitParameters {
    bool m_bIsScratch;
    bool m_bSerialization;
    // XP2 declaration 0x2ab4410
    PlayerDiploInitParameters();
};

} // namespace GameCore::Player
