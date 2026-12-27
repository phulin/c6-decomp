#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitInitiationYieldPopulation final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23d80f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8110
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d81d0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d81f0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
