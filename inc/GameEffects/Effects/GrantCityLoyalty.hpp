#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantCityLoyalty final : public GameEffects::Effects::CityEffect {
    GameEffects::ArgumentNumeric m_Amount;
public:
    // XP2 declaration 0x23ae0e0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ae100
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ae190
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23ae1d0
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x23ae1e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
