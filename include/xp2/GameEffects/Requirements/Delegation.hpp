#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class Delegation : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2378a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2378b80
    // XP2 declaration 0x2378c00
    virtual ~Delegation();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnEstablishedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnEndedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
