#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class ActivateVolcanoes : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x23cc680
    static const char * GetTypeName();
    // XP2 declaration 0x23cc690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cc6a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cc730
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x23cc7d0
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2437250
    virtual ~ActivateVolcanoes();
    // XP2 declaration 0x25e13a0
    static void Construct();
private:
    int m_Percentage;  // 0x8
};

} // namespace GameEffects::Effects
