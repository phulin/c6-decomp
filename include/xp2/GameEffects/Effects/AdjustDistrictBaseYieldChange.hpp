#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictBaseYieldChange : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234a2a0
    static const char * GetTypeName();
    // XP2 declaration 0x234a2b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24318a0
    virtual ~AdjustDistrictBaseYieldChange();
    // XP2 declaration 0x2481910
    AdjustDistrictBaseYieldChange();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
