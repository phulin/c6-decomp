#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitClearTerrainStartMovement final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2355be0
    static const char * GetTypeName();
    // XP2 declaration 0x2355bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2355c00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2355c80
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2355ca0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
