#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRockBandLevelNationalPark : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d68a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d68b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24382a0
    virtual ~AdjustRockBandLevelNationalPark();
    // XP2 declaration 0x260b7a0
    AdjustRockBandLevelNationalPark();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
