#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitForceRetreat : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357840
    static const char * GetTypeName();
    // XP2 declaration 0x2357850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432fb0
    virtual ~AdjustUnitForceRetreat();
    // XP2 declaration 0x24b97d0
    AdjustUnitForceRetreat();
private:
    bool m_bForceRetreat;  // 0x8
};

} // namespace xp2::GameEffects::Effects
