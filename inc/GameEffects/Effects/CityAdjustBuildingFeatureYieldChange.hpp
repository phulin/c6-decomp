#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class CityAdjustBuildingFeatureYieldChange final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
public:
    // XP2 declaration 0x235e940
    static const char * GetTypeName();
    // XP2 declaration 0x235e950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235e9f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235eae0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235eb10
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
