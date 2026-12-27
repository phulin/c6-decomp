#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class EnableUnitFaithPurchase final : public GameEffects::Effects::CityEffect {
    std::string m_szTag;
public:
    // XP2 declaration 0x23696b0
    static const char * GetTypeName();
    // XP2 declaration 0x23696c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23696d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23697c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23697f0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
