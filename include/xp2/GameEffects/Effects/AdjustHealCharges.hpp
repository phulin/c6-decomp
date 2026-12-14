#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustHealCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x234d540
    static const char * GetTypeName();
    // XP2 declaration 0x234d550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d560
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d5e0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x234d600
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2431e80
    virtual ~AdjustHealCharges();
    // XP2 declaration 0x248fb60
    AdjustHealCharges();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
