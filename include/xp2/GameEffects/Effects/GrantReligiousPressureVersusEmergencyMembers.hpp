#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantReligiousPressureVersusEmergencyMembers : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ae5d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae5e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436d70
    // XP2 declaration 0x2436da0
    virtual ~GrantReligiousPressureVersusEmergencyMembers();
    // XP2 declaration 0x25a1a10
    GrantReligiousPressureVersusEmergencyMembers();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
    int m_Range;  // 0x1c
};

} // namespace xp2::GameEffects::Effects
