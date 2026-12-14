#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasAnyWonder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2375180
    // XP2 declaration 0x2375200
    virtual ~CityHasAnyWonder();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
