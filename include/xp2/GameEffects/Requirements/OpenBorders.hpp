#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class OpenBorders : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237ae70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237b100
    // XP2 declaration 0x237b1b0
    virtual ~OpenBorders();
private:
    int m_gracePeriod;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnEstablishedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnEndedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnOwnerTurnStarted;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
