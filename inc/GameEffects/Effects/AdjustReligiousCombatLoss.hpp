#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AdjustReligiousCombatLoss final : public GameEffects::Effects::BeliefEffect {
    int m_iReductionPercent;
public:
    // XP2 declaration 0x2353980
    static const char * GetTypeName();
    // XP2 declaration 0x2353990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23539a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353a20
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353a60
    virtual bool Remove(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353aa0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
