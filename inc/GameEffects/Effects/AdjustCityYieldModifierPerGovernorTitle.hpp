#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldModifierPerGovernorTitle final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x23a3ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3ee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3fb0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3ff0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
