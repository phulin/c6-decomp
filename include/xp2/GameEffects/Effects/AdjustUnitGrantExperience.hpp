#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitGrantExperience : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2357bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433060
    virtual ~AdjustUnitGrantExperience();
    // XP2 declaration 0x24bad50
    AdjustUnitGrantExperience();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
