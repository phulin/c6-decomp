#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustEmbarkedUnitMovement : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234b4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ac0
    virtual ~AdjustEmbarkedUnitMovement();
    // XP2 declaration 0x2487470
    AdjustEmbarkedUnitMovement();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
