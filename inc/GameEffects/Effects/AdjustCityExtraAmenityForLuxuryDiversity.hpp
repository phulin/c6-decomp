#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityExtraAmenityForLuxuryDiversity final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23ce9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce9f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cea70
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cea90
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
