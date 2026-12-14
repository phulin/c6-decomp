#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitParadropAbility : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23a95f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436580
    virtual ~AdjustUnitParadropAbility();
    // XP2 declaration 0x25958a0
    AdjustUnitParadropAbility();
private:
    bool m_CanParadrop;  // 0x8
};

} // namespace xp2::GameEffects::Effects
