#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class CityRemoveOtherReligions final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x235f2a0
    static const char * GetTypeName();
    // XP2 declaration 0x235f2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235f2c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235f340
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235f3b0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
