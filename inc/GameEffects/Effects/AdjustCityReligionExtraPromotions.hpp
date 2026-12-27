#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityReligionExtraPromotions final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2347980
    static const char * GetTypeName();
    // XP2 declaration 0x2347990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23479a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347a20
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2347a40
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
