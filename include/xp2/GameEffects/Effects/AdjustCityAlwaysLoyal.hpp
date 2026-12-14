#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAlwaysLoyal : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a28e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a28f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24359f0
    virtual ~AdjustCityAlwaysLoyal();
    // XP2 declaration 0x2577cb0
    AdjustCityAlwaysLoyal();
private:
    bool b_AlwaysLoyal;  // 0x8
};

} // namespace xp2::GameEffects::Effects
