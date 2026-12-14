#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Component/IInstance.hpp"

namespace xp2::GameCore::Player {

class Bonuses : public GameCore::Player::Component::IInstance {
public:
    // XP2 declaration 0x2a56710
    // XP2 declaration 0x2a56780
    virtual ~Bonuses();
    // XP2 declaration 0x2a567a0
    GameCore::Player::Bonuses & operator=(const GameCore::Player::Bonuses & rhs);
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Bonuses>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Bonuses>"> m_iFlatBonuses;  // 0xb0
    const GameCore::Player::Instance * m_pPlayer;  // 0xe0
};

} // namespace xp2::GameCore::Player
