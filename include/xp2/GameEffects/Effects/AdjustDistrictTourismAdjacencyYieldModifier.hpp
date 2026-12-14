#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictTourismAdjacencyYieldModifier : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x234abd0
    static const char * GetTypeName();
    // XP2 declaration 0x234abe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24319a0
    virtual ~AdjustDistrictTourismAdjacencyYieldModifier();
    // XP2 declaration 0x2484410
    AdjustDistrictTourismAdjacencyYieldModifier();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
