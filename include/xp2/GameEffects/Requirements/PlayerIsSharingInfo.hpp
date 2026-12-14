#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSharingInfo : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bfe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c0240
    // XP2 declaration 0x23c03b0
    virtual ~PlayerIsSharingInfo();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnOpenBordersEstablished;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnOpenBordersEnded;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnDelegationEstablished;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnDelegationEnded;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnEmbassyEstablished;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_OnEmbassyEnded;  // 0xd8
    xp2::Type<"GameCore::Message::Handle"> m_OnFriendshipEstablished;  // 0xe8
    xp2::Type<"GameCore::Message::Handle"> m_OnFriendshipEnded;  // 0xf8
    bool m_bSharingInfoWell;  // 0x108
};

} // namespace xp2::GameEffects::Requirements
