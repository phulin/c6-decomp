#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustAllDistrictProductionModifier final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2344910
    static const char * GetTypeName();
    // XP2 declaration 0x2344920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344930
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23449b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23449d0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
