#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityExtraDistricts final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23468a0
    static const char * GetTypeName();
    // XP2 declaration 0x23468b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23468c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2346940
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2346960
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
