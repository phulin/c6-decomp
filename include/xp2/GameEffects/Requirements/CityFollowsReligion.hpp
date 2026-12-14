#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityFollowsReligion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2374d70
    static const char * GetTypeName();
    // XP2 declaration 0x2374d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2374e40
    // XP2 declaration 0x2374ea0
    virtual ~CityFollowsReligion();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityChangesReligionEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
