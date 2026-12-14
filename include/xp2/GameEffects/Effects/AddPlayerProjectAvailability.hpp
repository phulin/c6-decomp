#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddPlayerProjectAvailability : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2344080
    static const char * GetTypeName();
    // XP2 declaration 0x2344090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ed0
    virtual ~AddPlayerProjectAvailability();
    // XP2 declaration 0x246a560
    AddPlayerProjectAvailability();
private:
    GameCore::ProjectTypes m_ProjectType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
