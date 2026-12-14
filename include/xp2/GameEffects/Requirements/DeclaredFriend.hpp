#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class DeclaredFriend : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23783d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2378520
    // XP2 declaration 0x23785a0
    virtual ~DeclaredFriend();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnDeclaredFriendHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
