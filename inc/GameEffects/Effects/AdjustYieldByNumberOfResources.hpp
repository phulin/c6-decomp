#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustYieldByNumberOfResources final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x235cdb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235cdd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235ce90
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235ceb0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
