#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::PlayerComponent
namespace GameCore::AI {
class PlayerComponent {
public:
    // XP2 declaration 0x2824740
    PlayerComponent();
    // XP2 declaration 0x2824750
    // XP2 declaration 0x2824760
    virtual ~PlayerComponent();  // virtual slot 0
    // No separate body
    virtual void Initialize(GameCore::Player::IInstance *) = 0;  // virtual slot 2
    // No separate body
    virtual void Uninitialize() = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
