#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerImprovedRouteLevel : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x234ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234ebf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ec70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234ec90
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2432100
    virtual ~AdjustPlayerImprovedRouteLevel();
    // XP2 declaration 0x2496760
    static void Construct();
private:
    int m_iImprovedRouteLevel;  // 0x8
};

} // namespace GameEffects::Effects
