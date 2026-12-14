#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeResourceFromUnitPlot : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236aca0
    static const char * GetTypeName();
    // XP2 declaration 0x236acb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24344f0
    virtual ~GrantFreeResourceFromUnitPlot();
    // XP2 declaration 0x24e6590
    GrantFreeResourceFromUnitPlot();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
