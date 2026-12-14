#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligionIgnorePressure : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3630
    static const char * GetTypeName();
    // XP2 declaration 0x23a3640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435bb0
    virtual ~AdjustCityReligionIgnorePressure();
    // XP2 declaration 0x257c830
    AdjustCityReligionIgnorePressure();
private:
    bool m_bEnable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
