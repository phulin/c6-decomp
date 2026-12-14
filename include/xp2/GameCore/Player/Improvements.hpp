#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Improvements {
public:
    // XP2 declaration 0x2b1cf00
    ~Improvements();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Improvements>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Improvements>"> m_aiImprovements;  // 0x98
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Player::Improvements>"> m_uiImprovementArraySize;  // 0xc0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0xd8
};

} // namespace xp2::GameCore::Player
