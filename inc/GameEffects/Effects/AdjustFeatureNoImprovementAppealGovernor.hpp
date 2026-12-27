#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameEffects/GovernorReference.hpp"

namespace GameEffects::Effects {

class AdjustFeatureNoImprovementAppealGovernor final : public GameEffects::Effects::GovernorEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23d03c0
    static const char * GetTypeName();
    // XP2 declaration 0x23d03d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d03e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0460
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23d0480
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
