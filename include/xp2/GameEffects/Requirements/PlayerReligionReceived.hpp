#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerReligionReceived : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2388b50
    static const char * GetTypeName();
    // XP2 declaration 0x2388b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2388c20
    // XP2 declaration 0x2388c80
    virtual ~PlayerReligionReceived();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
