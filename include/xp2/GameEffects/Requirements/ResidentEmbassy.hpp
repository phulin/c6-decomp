#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class ResidentEmbassy : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23914c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23915e0
    // XP2 declaration 0x2391660
    virtual ~ResidentEmbassy();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnEstablishedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnEndedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
