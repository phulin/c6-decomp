#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitHiddenVisibility : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358680
    static const char * GetTypeName();
    // XP2 declaration 0x2358690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433140
    virtual ~AdjustUnitHiddenVisibility();
    // XP2 declaration 0x24bd2f0
    AdjustUnitHiddenVisibility();
private:
    bool m_bHidden;  // 0x8
};

} // namespace xp2::GameEffects::Effects
