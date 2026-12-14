#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityReligionIgnoreCombat : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3560
    static const char * GetTypeName();
    // XP2 declaration 0x23a3570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435b90
    virtual ~AdjustCityReligionIgnoreCombat();
    // XP2 declaration 0x257c2d0
    AdjustCityReligionIgnoreCombat();
private:
    bool m_bEnable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
