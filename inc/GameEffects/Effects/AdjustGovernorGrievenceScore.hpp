#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/GovernorEffect.hpp"
#include "GameEffects/GovernorReference.hpp"

namespace GameEffects::Effects {

class AdjustGovernorGrievenceScore final : public GameEffects::Effects::GovernorEffect {
    int m_Score;
    int m_Turns;
public:
    // XP2 declaration 0x23d0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0e70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0f40
    virtual bool Apply(GameEffects::GovernorReference object);
    // XP2 declaration 0x23d0f60
    virtual bool Remove(GameEffects::GovernorReference object);
};

} // namespace GameEffects::Effects
