#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictYieldBasedOnAdjacencyBonus : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234aeb0
    static const char * GetTypeName();
    // XP2 declaration 0x234aec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431a00
    virtual ~AdjustDistrictYieldBasedOnAdjacencyBonus();
    // XP2 declaration 0x2485430
    AdjustDistrictYieldBasedOnAdjacencyBonus();
private:
    GameCore::YieldTypes m_YieldToMirror;  // 0x8
    GameCore::YieldTypes m_YieldToGrant;  // 0xc
};

} // namespace xp2::GameEffects::Effects
