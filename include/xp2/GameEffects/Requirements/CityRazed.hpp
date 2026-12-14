#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityRazed : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b42d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b43e0
    // XP2 declaration 0x23b4440
    virtual ~CityRazed();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityRazedHandle;  // 0x88
    bool m_onlyOwnersCity;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
