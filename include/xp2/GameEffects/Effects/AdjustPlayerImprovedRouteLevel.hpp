#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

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
    AdjustPlayerImprovedRouteLevel();
private:
    int m_iImprovedRouteLevel;  // 0x8
};

} // namespace xp2::GameEffects::Effects
