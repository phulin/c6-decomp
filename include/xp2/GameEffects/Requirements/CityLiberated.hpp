#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityLiberated : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b3510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b3620
    // XP2 declaration 0x23b3680
    virtual ~CityLiberated();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityLiberatedHandle;  // 0x88
    bool m_onlyOwnersCity;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
