#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCitySpyBonus : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347b30
    static const char * GetTypeName();
    // XP2 declaration 0x2347b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24314a0
    virtual ~AdjustCitySpyBonus();
    // XP2 declaration 0x24789f0
    AdjustCitySpyBonus();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
