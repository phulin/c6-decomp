#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerWithShieldOrOnIt : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23895d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23897a0
    // XP2 declaration 0x2389820
    virtual ~PlayerWithShieldOrOnIt();
private:
    int m_agreementValue;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnDealEnactedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
