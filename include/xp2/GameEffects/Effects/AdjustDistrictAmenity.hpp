#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictAmenity : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a1a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a1b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431880
    virtual ~AdjustDistrictAmenity();
    // XP2 declaration 0x24813b0
    AdjustDistrictAmenity();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
