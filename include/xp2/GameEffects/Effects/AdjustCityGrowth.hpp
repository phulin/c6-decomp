#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityGrowth : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2346bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312c0
    virtual ~AdjustCityGrowth();
    // XP2 declaration 0x24737b0
    AdjustCityGrowth();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
