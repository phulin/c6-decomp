#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCitiesUrbanDefenses : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23458e0
    static const char * GetTypeName();
    // XP2 declaration 0x23458f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431120
    virtual ~AdjustCitiesUrbanDefenses();
    // XP2 declaration 0x24701a0
    AdjustCitiesUrbanDefenses();
private:
    int m_iDefenseValue;  // 0x8
};

} // namespace xp2::GameEffects::Effects
