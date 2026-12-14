#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustGainsAllFollowerBeliefs : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c9b0
    static const char * GetTypeName();
    // XP2 declaration 0x234c9c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d40
    virtual ~AdjustGainsAllFollowerBeliefs();
    // XP2 declaration 0x248c540
    AdjustGainsAllFollowerBeliefs();
private:
    int m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
