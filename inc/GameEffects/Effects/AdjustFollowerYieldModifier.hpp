#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustFollowerYieldModifier final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x234c3e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c3f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c400
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c4c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234c4e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
