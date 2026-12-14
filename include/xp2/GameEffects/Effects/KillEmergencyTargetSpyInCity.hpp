#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class KillEmergencyTargetSpyInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23aea40
    static const char * GetTypeName();
    // XP2 declaration 0x23aea50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436dc0
    // XP2 declaration 0x2436df0
    virtual ~KillEmergencyTargetSpyInCity();
    // XP2 declaration 0x25a1f70
    KillEmergencyTargetSpyInCity();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
};

} // namespace xp2::GameEffects::Effects
