#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TechTypes.hpp"
#include "GameEffects/BeliefReference.hpp"
#include "GameEffects/Effects/BeliefEffect.hpp"

namespace GameEffects::Effects {

class AdjustReligiousSpreadStrength final : public GameEffects::Effects::BeliefEffect {
    int m_iSpreadMultiplier;
    GameCore::TechTypes m_eSpreadEnhancingTech;
    int m_iTechEnabledSpreadMultiplier;
public:
    // XP2 declaration 0x2353be0
    static const char * GetTypeName();
    // XP2 declaration 0x2353bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353c00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2353d20
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2353d60
    virtual bool Remove(GameEffects::BeliefReference object);
};

} // namespace GameEffects::Effects
