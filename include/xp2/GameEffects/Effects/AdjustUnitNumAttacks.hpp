#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitNumAttacks : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2359de0
    static const char * GetTypeName();
    // XP2 declaration 0x2359df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433450
    virtual ~AdjustUnitNumAttacks();
    // XP2 declaration 0x24c3e80
    AdjustUnitNumAttacks();
private:
    int m_iNumAttacks;  // 0x8
};

} // namespace xp2::GameEffects::Effects
