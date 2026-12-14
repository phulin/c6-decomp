#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustForbidLandRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c500
    static const char * GetTypeName();
    // XP2 declaration 0x234c510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ca0
    virtual ~AdjustForbidLandRoute();
    // XP2 declaration 0x248aa60
    AdjustForbidLandRoute();
private:
    bool m_Domestic;  // 0x8
};

} // namespace xp2::GameEffects::Effects
