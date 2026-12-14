#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantYieldBasedOnCurrentYieldRate : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236ed60
    static const char * GetTypeName();
    // XP2 declaration 0x236ed70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434a50
    virtual ~GrantYieldBasedOnCurrentYieldRate();
    // XP2 declaration 0x24f2af0
    GrantYieldBasedOnCurrentYieldRate();
private:
    GameCore::YieldTypes m_YieldToGrant;  // 0x8
    GameCore::YieldTypes m_YieldToBaseOn;  // 0xc
    GameEffects::ArgumentNumeric m_Multiplier;  // 0x10
};

} // namespace xp2::GameEffects::Effects
