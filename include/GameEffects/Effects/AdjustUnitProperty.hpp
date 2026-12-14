#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitProperty : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235a930
    static const char * GetTypeName();
    // XP2 declaration 0x235a940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235aa40
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235aa90
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2433590
    virtual ~AdjustUnitProperty();
    // XP2 declaration 0x24c64b0
    static void Construct();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
