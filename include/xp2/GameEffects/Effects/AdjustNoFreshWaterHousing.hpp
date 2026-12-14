#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustNoFreshWaterHousing : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234dd30
    static const char * GetTypeName();
    // XP2 declaration 0x234dd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f40
    virtual ~AdjustNoFreshWaterHousing();
    // XP2 declaration 0x2491be0
    AdjustNoFreshWaterHousing();
private:
    bool m_NoHousing;  // 0x8
};

} // namespace xp2::GameEffects::Effects
