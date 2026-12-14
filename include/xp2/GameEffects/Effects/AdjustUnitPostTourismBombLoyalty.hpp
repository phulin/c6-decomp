#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPostTourismBombLoyalty : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d8660
    static const char * GetTypeName();
    // XP2 declaration 0x23d8670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24386a0
    virtual ~AdjustUnitPostTourismBombLoyalty();
    // XP2 declaration 0x26153a0
    AdjustUnitPostTourismBombLoyalty();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
