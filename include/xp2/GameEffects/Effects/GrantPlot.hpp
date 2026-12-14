#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlot : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236c540
    static const char * GetTypeName();
    // XP2 declaration 0x236c550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434750
    virtual ~GrantPlot();
    // XP2 declaration 0x24ec210
    GrantPlot();
};

} // namespace xp2::GameEffects::Effects
