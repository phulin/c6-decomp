#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class PlayerComponent {
public:
    PlayerComponent();
    // XP2 declaration 0x2824760
    virtual ~PlayerComponent();
    virtual void Initialize(GameCore::Player::IInstance *) = 0;
    virtual void Uninitialize() = 0;
};

} // namespace GameCore::AI
