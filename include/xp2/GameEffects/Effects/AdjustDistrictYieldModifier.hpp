#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictYieldModifier : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234b0e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b0f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a40
    virtual ~AdjustDistrictYieldModifier();
    // XP2 declaration 0x2485ef0
    AdjustDistrictYieldModifier();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
