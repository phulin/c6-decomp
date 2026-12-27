#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/Effects/DistrictEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictYieldBasedOnAdjacencyBonus final : public GameEffects::Effects::DistrictEffect {
    GameCore::YieldTypes m_YieldToMirror;
    GameCore::YieldTypes m_YieldToGrant;
public:
    // XP2 declaration 0x234aeb0
    static const char * GetTypeName();
    // XP2 declaration 0x234aec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234aed0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234af80
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234afa0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
