#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class Denounced : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2379020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379160
    // XP2 declaration 0x23791e0
    virtual ~Denounced();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDenouncedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDenounceEndedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
