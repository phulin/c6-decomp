#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlwaysFullReligiousTourism : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234e0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431fa0
    virtual ~AdjustPlayerAlwaysFullReligiousTourism();
    // XP2 declaration 0x2492c00
    AdjustPlayerAlwaysFullReligiousTourism();
private:
    bool m_bEnable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
