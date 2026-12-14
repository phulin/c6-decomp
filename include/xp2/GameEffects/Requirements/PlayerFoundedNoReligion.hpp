#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerFoundedNoReligion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23baef0
    static const char * GetTypeName();
    // XP2 declaration 0x23baf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bafc0
    // XP2 declaration 0x23bb020
    virtual ~PlayerFoundedNoReligion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnReligionFoundedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
