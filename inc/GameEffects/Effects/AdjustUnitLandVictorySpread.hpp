#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitLandVictorySpread final : public GameEffects::Effects::UnitEffect {
    bool m_bLandVictorySpread;
public:
    // XP2 declaration 0x2359460
    static const char * GetTypeName();
    // XP2 declaration 0x2359470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359480
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23594e0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2359500
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
