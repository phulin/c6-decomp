#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitGreatPersonCharges : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357f80
    static const char * GetTypeName();
    // XP2 declaration 0x2357f90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24330c0
    virtual ~AdjustUnitGreatPersonCharges();
    // XP2 declaration 0x24bbd70
    AdjustUnitGreatPersonCharges();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
