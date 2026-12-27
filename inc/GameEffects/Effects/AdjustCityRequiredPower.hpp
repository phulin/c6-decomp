#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityRequiredPower final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23cf2a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf2c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf340
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf380
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
