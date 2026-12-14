#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitWaterProtection : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235c130
    static const char * GetTypeName();
    // XP2 declaration 0x235c140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433820
    virtual ~AdjustUnitWaterProtection();
    // XP2 declaration 0x24cbb80
    AdjustUnitWaterProtection();
private:
    int m_iWaterResistance;  // 0x8
};

} // namespace xp2::GameEffects::Effects
