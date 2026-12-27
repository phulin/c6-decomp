#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustNaturalWonderAmenity final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23d21a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d21b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d21c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2240
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d2260
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x23d2280
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
