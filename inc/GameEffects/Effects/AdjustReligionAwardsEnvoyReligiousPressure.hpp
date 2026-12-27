#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AdjustReligionAwardsEnvoyReligiousPressure final : public GameEffects::Effects::BeliefEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a8610
    static const char * GetTypeName();
    // XP2 declaration 0x23a8620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8630
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a86b0
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x23a8710
    virtual bool Remove(GameEffects::BeliefReference object);
};

} // namespace GameEffects::Effects
