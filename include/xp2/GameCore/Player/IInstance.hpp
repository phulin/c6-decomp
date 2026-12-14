#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class IInstance {
public:
    // XP2 declaration 0x2b1c630
    virtual ~IInstance();
private:
    xp2::Type<"GameCore::Player::IInstance::ComponentArray"> m_kComponents;  // 0x8
    xp2::Type<"GameCore::Player::IInstance::AIComponentArray"> m_kAIComponents;  // 0x20
};

} // namespace xp2::GameCore::Player
