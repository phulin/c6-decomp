#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitHeal : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2358060
    static const char * GetTypeName();
    // XP2 declaration 0x2358070
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24330e0
    virtual ~AdjustUnitHeal();
    // XP2 declaration 0x24bc2d0
    AdjustUnitHeal();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
