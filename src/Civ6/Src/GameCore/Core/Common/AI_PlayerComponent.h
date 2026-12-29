#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

namespace GameCore::AI { class PlayerComponent; }

namespace GameCore::AI {

using PlayerComponentPtr = std::unique_ptr<GameCore::AI::PlayerComponent, std::default_delete<GameCore::AI::PlayerComponent> >;

} // namespace GameCore::AI
