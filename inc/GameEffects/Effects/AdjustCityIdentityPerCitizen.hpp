#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityIdentityPerCitizen final : public GameEffects::Effects::CityEffect {
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x23a2ff0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3010
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a30a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a30e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
