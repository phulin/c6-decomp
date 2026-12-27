#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/LocalizationString.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameEffects::Effects {

class RiverAdjacency final : public GameEffects::Effects::CityEffect {
    GameCore::DistrictTypes m_District;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    GameCore::LocalizationString m_Description;
public:
    // XP2 declaration 0x23aef40
    static const char * GetTypeName();
    // XP2 declaration 0x23aef50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af010
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23af170
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23af200
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
