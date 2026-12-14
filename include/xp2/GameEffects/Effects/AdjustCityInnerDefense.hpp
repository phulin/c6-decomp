#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityInnerDefense : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347170
    static const char * GetTypeName();
    // XP2 declaration 0x2347180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431360
    virtual ~AdjustCityInnerDefense();
    // XP2 declaration 0x24752c0
    AdjustCityInnerDefense();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
