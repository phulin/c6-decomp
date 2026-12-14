#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantUnitNaturalWonderYield : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236e390
    static const char * GetTypeName();
    // XP2 declaration 0x236e3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24349b0
    virtual ~GrantUnitNaturalWonderYield();
    // XP2 declaration 0x24f0fd0
    GrantUnitNaturalWonderYield();
private:
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
