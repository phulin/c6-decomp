#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class DefensivePact : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2378740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2378860
    // XP2 declaration 0x23788e0
    virtual ~DefensivePact();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnEstablishedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnEndedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
