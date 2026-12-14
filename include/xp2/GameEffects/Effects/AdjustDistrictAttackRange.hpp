#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/DistrictEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictAttackRange : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x23cfe00
    static const char * GetTypeName();
    // XP2 declaration 0x23cfe10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437870
    virtual ~AdjustDistrictAttackRange();
    // XP2 declaration 0x25f0ac0
    AdjustDistrictAttackRange();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
