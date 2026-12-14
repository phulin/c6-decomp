#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpyCounterspyAdjacentLevelBoost : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6c20
    static const char * GetTypeName();
    // XP2 declaration 0x23d6c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438320
    virtual ~AdjustSpyCounterspyAdjacentLevelBoost();
    // XP2 declaration 0x260cd20
    AdjustSpyCounterspyAdjacentLevelBoost();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
