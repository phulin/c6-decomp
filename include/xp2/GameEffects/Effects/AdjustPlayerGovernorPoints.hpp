#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerGovernorPoints : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a76c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a76d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436290
    virtual ~AdjustPlayerGovernorPoints();
    // XP2 declaration 0x258e110
    AdjustPlayerGovernorPoints();
private:
    int m_iGovernorPointDelta;  // 0x8
};

} // namespace xp2::GameEffects::Effects
