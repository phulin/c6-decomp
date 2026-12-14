#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitMovement : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359990
    static const char * GetTypeName();
    // XP2 declaration 0x23599a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433350
    virtual ~AdjustUnitMovement();
    // XP2 declaration 0x24c23a0
    AdjustUnitMovement();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
