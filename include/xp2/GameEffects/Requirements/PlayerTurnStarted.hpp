#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerTurnStarted : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23892b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2389370
    // XP2 declaration 0x23893d0
    virtual ~PlayerTurnStarted();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
