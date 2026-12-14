#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEscortMobility : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357220
    static const char * GetTypeName();
    // XP2 declaration 0x2357230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ea0
    virtual ~AdjustUnitEscortMobility();
    // XP2 declaration 0x24b7230
    AdjustUnitEscortMobility();
private:
    bool m_bEscortMobility;  // 0x8
};

} // namespace xp2::GameEffects::Effects
