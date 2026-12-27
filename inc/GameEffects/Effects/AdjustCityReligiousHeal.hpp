#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityReligiousHeal final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a38c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a38d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a38e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3960
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3980
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
