#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class DisableGrievanceDecay : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dc710
    static const char * GetTypeName();
    // XP2 declaration 0x23dc720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438ae0
    virtual ~DisableGrievanceDecay();
    // XP2 declaration 0x261d500
    DisableGrievanceDecay();
private:
    bool m_Disable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
