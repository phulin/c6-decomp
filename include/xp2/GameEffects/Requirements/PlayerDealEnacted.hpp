#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerDealEnacted : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237d0e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237d1a0
    // XP2 declaration 0x237d200
    virtual ~PlayerDealEnacted();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
