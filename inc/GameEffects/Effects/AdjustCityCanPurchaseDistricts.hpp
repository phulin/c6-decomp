#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityCanPurchaseDistricts final : public GameEffects::Effects::CityEffect {
    bool b_CanPurchase;
public:
    // XP2 declaration 0x23a2ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a2bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2bc0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2c20
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a2c40
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
