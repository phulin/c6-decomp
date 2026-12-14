#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class Ally : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2373f10
    // XP2 declaration 0x2373f70
    virtual ~Ally();
    // XP2 declaration 0x2373fa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
