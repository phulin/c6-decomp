#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRockBandLevelDistrict : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6660
    static const char * GetTypeName();
    // XP2 declaration 0x23d6670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438260
    virtual ~AdjustRockBandLevelDistrict();
    // XP2 declaration 0x260ace0
    AdjustRockBandLevelDistrict();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
