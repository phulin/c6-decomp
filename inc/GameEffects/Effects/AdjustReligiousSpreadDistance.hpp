#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AdjustReligiousSpreadDistance final : public GameEffects::Effects::BeliefEffect {
    int m_iDistanceChange;
public:
    // XP2 declaration 0x2353ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2353ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353ad0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353b50
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353b90
    virtual bool Remove(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353bd0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
