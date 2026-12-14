#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/BaseEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityFreePower : public GameEffects::Effects::BaseEffect {
public:
    // XP2 declaration 0x23ceab0
    static const char * GetTypeName();
    // XP2 declaration 0x23ceac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437630
    virtual ~AdjustCityFreePower();
    // XP2 declaration 0x25eaa40
    AdjustCityFreePower();
private:
    int m_Amount;  // 0x8
    GameCore::FreePowerSourceTypes m_SourceType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
