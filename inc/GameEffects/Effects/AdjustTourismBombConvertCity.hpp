#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombConvertCity final : public GameEffects::Effects::UnitEffect {
    bool m_bConvert;
public:
    // XP2 declaration 0x23d6fa0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6fc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7020
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7050
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
