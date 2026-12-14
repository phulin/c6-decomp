#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitDisasterCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d7960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7a40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d7a60
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7a90
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x24384c0
    // XP2 declaration 0x24384f0
    virtual ~AdjustUnitDisasterCharges();
    // XP2 declaration 0x2611300
    AdjustUnitDisasterCharges();
private:
    int m_Amount;  // 0x8
    GameEffects::ModifierObjectReference m_Owner;  // 0x10
};

} // namespace xp2::GameEffects::Effects
