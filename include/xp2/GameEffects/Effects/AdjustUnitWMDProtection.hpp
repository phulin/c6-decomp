#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitWMDProtection : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235bf30
    static const char * GetTypeName();
    // XP2 declaration 0x235bf40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433800
    virtual ~AdjustUnitWMDProtection();
    // XP2 declaration 0x24cb620
    AdjustUnitWMDProtection();
private:
    int m_iBlastResistance;  // 0x8
    int m_iFalloutResistance;  // 0xc
};

} // namespace xp2::GameEffects::Effects
