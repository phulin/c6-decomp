#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityExtraAccumulateForStrategicDiversity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23ce7d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24375d0
    virtual ~AdjustCityExtraAccumulateForStrategicDiversity();
    // XP2 declaration 0x25e9a20
    AdjustCityExtraAccumulateForStrategicDiversity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
