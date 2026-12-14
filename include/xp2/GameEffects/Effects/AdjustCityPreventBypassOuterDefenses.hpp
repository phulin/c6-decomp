#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityPreventBypassOuterDefenses : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf200
    static const char * GetTypeName();
    // XP2 declaration 0x23cf210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24376f0
    virtual ~AdjustCityPreventBypassOuterDefenses();
    // XP2 declaration 0x25eca60
    AdjustCityPreventBypassOuterDefenses();
};

} // namespace xp2::GameEffects::Effects
