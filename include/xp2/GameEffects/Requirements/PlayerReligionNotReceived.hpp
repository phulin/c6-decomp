#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerReligionNotReceived : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23887e0
    static const char * GetTypeName();
    // XP2 declaration 0x23887f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2388930
    // XP2 declaration 0x2388990
    virtual ~PlayerReligionNotReceived();
private:
    int m_foundingDelay;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
