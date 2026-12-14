#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerFoundedOurReligion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237ef10
    static const char * GetTypeName();
    // XP2 declaration 0x237ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237efe0
    // XP2 declaration 0x237f040
    virtual ~PlayerFoundedOurReligion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
