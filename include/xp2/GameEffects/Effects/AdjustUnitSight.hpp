#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitSight : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235b480
    static const char * GetTypeName();
    // XP2 declaration 0x235b490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24336c0
    virtual ~AdjustUnitSight();
    // XP2 declaration 0x24c9050
    AdjustUnitSight();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
