#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustWaterHousing : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235c620
    static const char * GetTypeName();
    // XP2 declaration 0x235c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24338a0
    virtual ~AdjustWaterHousing();
    // XP2 declaration 0x24cd100
    AdjustWaterHousing();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
