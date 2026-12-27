#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/LocalizationString.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameEffects::Effects {

class ImprovementAdjacency final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::ImprovementTypes m_Improvement;
    GameCore::YieldTypes m_Yield;
    int m_TilesRequired;
    int m_Amount;
    GameCore::LocalizationString m_Description;
public:
    // XP2 declaration 0x236f690
    static const char * GetTypeName();
    // XP2 declaration 0x236f6a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236f6b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236f8a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236f920
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
