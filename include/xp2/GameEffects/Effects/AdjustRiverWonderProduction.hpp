#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRiverWonderProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2353fa0
    static const char * GetTypeName();
    // XP2 declaration 0x2353fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432980
    virtual ~AdjustRiverWonderProduction();
    // XP2 declaration 0x24ab480
    AdjustRiverWonderProduction();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
