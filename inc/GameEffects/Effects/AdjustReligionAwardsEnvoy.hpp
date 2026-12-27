#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AdjustReligionAwardsEnvoy final : public GameEffects::Effects::BeliefEffect {
    int m_Enable;
public:
    // XP2 declaration 0x23536a0
    static const char * GetTypeName();
    // XP2 declaration 0x23536b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23536c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353730
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353790
    virtual bool Remove(GameEffects::BeliefReference object);
};

} // namespace GameEffects::Effects
