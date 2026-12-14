#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Goody_Hut {
public:
    // XP2 declaration 0x2b06290
    ~Goody_Hut();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Goody_Hut>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pkParent;  // 0x98
    bool m_applyingGoody;  // 0xa0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Goody_Hut>"> m_aiPlayerGoodies;  // 0xa8
};

} // namespace xp2::GameCore::Player
