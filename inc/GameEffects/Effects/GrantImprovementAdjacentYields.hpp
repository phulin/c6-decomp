#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class GrantImprovementAdjacentYields final : public GameEffects::Effects::BaseEffect {
    int m_iScalingFactor;
public:
    // XP2 declaration 0x23ae1f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ae200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ae210
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ae2a0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ae500
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
