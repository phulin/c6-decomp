#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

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
    AdjustUnitProperty();
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
