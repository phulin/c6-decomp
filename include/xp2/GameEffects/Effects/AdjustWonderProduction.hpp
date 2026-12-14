#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWonderProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235cbb0
    static const char * GetTypeName();
    // XP2 declaration 0x235cbc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338e0
    virtual ~AdjustWonderProduction();
    // XP2 declaration 0x24cdbc0
    AdjustWonderProduction();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
