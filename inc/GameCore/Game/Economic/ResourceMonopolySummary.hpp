#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Economic {

struct ResourceMonopolySummary {
    GameCore::PlayerTypes m_ePlayer;
    int m_iResourceAmount;
    // XP2 declaration 0x264d060
    AutoVariableString toString() const;
    // XP2 declaration 0x264f800
    ResourceMonopolySummary();
};

} // namespace GameCore::Game::Economic
