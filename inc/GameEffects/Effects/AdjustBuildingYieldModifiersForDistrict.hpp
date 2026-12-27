#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustBuildingYieldModifiersForDistrict final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23a2230
    static const char * GetTypeName();
    // XP2 declaration 0x23a2240
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2250
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2350
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a2400
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
