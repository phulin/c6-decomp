#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityExtraAccumulate : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ce6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24375b0
    virtual ~AdjustCityExtraAccumulate();
    // XP2 declaration 0x25e94c0
    AdjustCityExtraAccumulate();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
