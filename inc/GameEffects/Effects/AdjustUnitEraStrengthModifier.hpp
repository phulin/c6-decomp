#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitEraStrengthModifier final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2357110
    static const char * GetTypeName();
    // XP2 declaration 0x2357120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357130
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23571b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23571e0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2357210
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
