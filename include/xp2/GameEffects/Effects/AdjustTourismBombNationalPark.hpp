#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTourismBombNationalPark : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d71a0
    static const char * GetTypeName();
    // XP2 declaration 0x23d71b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24383c0
    virtual ~AdjustTourismBombNationalPark();
    // XP2 declaration 0x260e800
    AdjustTourismBombNationalPark();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
