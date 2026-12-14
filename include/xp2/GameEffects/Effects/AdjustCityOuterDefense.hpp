#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityOuterDefense : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2347250
    static const char * GetTypeName();
    // XP2 declaration 0x2347260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431380
    virtual ~AdjustCityOuterDefense();
    // XP2 declaration 0x2475820
    AdjustCityOuterDefense();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
