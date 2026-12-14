#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCitiesFreshWaterBonus : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2345810
    static const char * GetTypeName();
    // XP2 declaration 0x2345820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431100
    virtual ~AdjustCitiesFreshWaterBonus();
    // XP2 declaration 0x246fc40
    AdjustCitiesFreshWaterBonus();
private:
    bool m_bHasBonus;  // 0x8
};

} // namespace xp2::GameEffects::Effects
