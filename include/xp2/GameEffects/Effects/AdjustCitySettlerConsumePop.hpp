#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCitySettlerConsumePop : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a3a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435c50
    virtual ~AdjustCitySettlerConsumePop();
    // XP2 declaration 0x257e310
    AdjustCitySettlerConsumePop();
private:
    bool b_Consume;  // 0x8
};

} // namespace xp2::GameEffects::Effects
