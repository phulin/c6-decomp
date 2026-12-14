#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Quests {
public:
    // XP2 declaration 0x2b341c0
    ~Quests();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Quests>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
};

} // namespace xp2::GameCore::Player
