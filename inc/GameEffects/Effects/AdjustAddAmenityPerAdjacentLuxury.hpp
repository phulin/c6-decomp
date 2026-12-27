#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustAddAmenityPerAdjacentLuxury final : public GameEffects::Effects::CityEffect {
    bool m_AddAmenity;
public:
    // XP2 declaration 0x2344830
    static const char * GetTypeName();
    // XP2 declaration 0x2344840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344850
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23448b0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23448e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
