#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class IInstance; }

namespace GameCore::AI {

class PlayerComponent {
public:
    // XP2 declaration 0x2824740
    PlayerComponent();
    // XP2 declaration 0x2824750
    // XP2 declaration 0x2824760
    virtual ~PlayerComponent();
    virtual void Initialize(GameCore::Player::IInstance *) = 0;
    virtual void Uninitialize() = 0;
};

} // namespace GameCore::AI
