#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitProperty final : public GameEffects::Effects::UnitEffect {
    uint32_t m_Key;
    int32_t m_Amount;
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
};

} // namespace GameEffects::Effects
