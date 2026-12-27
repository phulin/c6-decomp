#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitFaithOnDistrictPlunder final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a9430
    static const char * GetTypeName();
    // XP2 declaration 0x23a9440
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9450
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a94d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a94f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
