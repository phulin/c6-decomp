#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::Game::Economic {

struct PlayerIndustry {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    bool m_bDisabled;
    // XP2 declaration 0x264d0c0
    AutoVariableString toString() const;
    // XP2 declaration 0x264cb80
    PlayerIndustry();
};

} // namespace GameCore::Game::Economic
