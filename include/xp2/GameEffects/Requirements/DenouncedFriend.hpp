#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class DenouncedFriend : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2379340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379400
    // XP2 declaration 0x2379460
    virtual ~DenouncedFriend();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
