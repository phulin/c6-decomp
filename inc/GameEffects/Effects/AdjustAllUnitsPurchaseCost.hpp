#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustAllUnitsPurchaseCost final : public GameEffects::Effects::CityEffect {
    int m_iAmount;
    bool m_bCivilian;
    std::string m_UnitDomain;
public:
    // XP2 declaration 0x23cd490
    static const char * GetTypeName();
    // XP2 declaration 0x23cd4a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cd4b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cd620
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cd7e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
