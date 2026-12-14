#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictYieldChange : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234afc0
    static const char * GetTypeName();
    // XP2 declaration 0x234afd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a20
    virtual ~AdjustDistrictYieldChange();
    // XP2 declaration 0x2485990
    AdjustDistrictYieldChange();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
