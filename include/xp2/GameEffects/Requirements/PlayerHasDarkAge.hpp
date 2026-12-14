#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasDarkAge : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bcaf0
    static const char * GetTypeName();
    // XP2 declaration 0x23bcb00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bcbc0
    // XP2 declaration 0x23bcc20
    virtual ~PlayerHasDarkAge();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDarkAgeChanged;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
