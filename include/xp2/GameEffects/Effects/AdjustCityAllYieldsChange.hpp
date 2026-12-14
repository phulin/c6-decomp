#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAllYieldsChange : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a25a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a25b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435990
    virtual ~AdjustCityAllYieldsChange();
    // XP2 declaration 0x2576c90
    AdjustCityAllYieldsChange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
