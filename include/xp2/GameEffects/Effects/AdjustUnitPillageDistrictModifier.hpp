#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPillageDistrictModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a96c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a96d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24365a0
    // XP2 declaration 0x24365d0
    virtual ~AdjustUnitPillageDistrictModifier();
    // XP2 declaration 0x2595e00
    AdjustUnitPillageDistrictModifier();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    int m_Amount;  // 0x18
};

} // namespace xp2::GameEffects::Effects
