#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitFriendlyTerritoryCombat : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23579f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433020
    virtual ~AdjustUnitFriendlyTerritoryCombat();
    // XP2 declaration 0x24ba290
    AdjustUnitFriendlyTerritoryCombat();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
