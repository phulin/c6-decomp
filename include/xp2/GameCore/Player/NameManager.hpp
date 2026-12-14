#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class NameManager {
public:
    // XP2 declaration 0x2b33f50
    ~NameManager();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::NameManager>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::NameManager>"> m_aiCitizenNameUsageCount;  // 0xa0
};

} // namespace xp2::GameCore::Player
