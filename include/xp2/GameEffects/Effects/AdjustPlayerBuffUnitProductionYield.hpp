#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBuffUnitProductionYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d2e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437d20
    virtual ~AdjustPlayerBuffUnitProductionYield();
    // XP2 declaration 0x25fcf10
    AdjustPlayerBuffUnitProductionYield();
private:
    GameCore::YieldTypes m_eProductionYield;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
