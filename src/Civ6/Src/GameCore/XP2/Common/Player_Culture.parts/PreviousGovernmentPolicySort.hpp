#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class GovernmentSlot; }

namespace GameCore::Player {

class PreviousGovernmentPolicySort {
public:
    // XP2 declaration 0x2a9aed0
    bool operator()(const GameCore::Player::GovernmentSlot & a, const GameCore::Player::GovernmentSlot & b);
};

} // namespace GameCore::Player
