#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantFreeResourceFromUnitPlot final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x236aca0
    static const char * GetTypeName();
    // XP2 declaration 0x236acb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236acc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ad40
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236adc0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236add0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
