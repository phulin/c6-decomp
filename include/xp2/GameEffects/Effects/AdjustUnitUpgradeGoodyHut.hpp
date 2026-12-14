#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitUpgradeGoodyHut : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235be20
    static const char * GetTypeName();
    // XP2 declaration 0x235be30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24337e0
    virtual ~AdjustUnitUpgradeGoodyHut();
    // XP2 declaration 0x24cb0c0
    AdjustUnitUpgradeGoodyHut();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
