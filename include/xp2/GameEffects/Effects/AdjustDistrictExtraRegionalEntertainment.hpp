#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictExtraRegionalEntertainment : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a4a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a4b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318e0
    virtual ~AdjustDistrictExtraRegionalEntertainment();
    // XP2 declaration 0x24823d0
    AdjustDistrictExtraRegionalEntertainment();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
