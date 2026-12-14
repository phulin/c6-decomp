#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictAirSlots : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a0c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a0d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431860
    virtual ~AdjustDistrictAirSlots();
    // XP2 declaration 0x2480e30
    AdjustDistrictAirSlots();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
