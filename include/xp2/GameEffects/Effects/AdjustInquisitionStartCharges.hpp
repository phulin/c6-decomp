#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustInquisitionStartCharges : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5500
    static const char * GetTypeName();
    // XP2 declaration 0x23a5510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435ed0
    virtual ~AdjustInquisitionStartCharges();
    // XP2 declaration 0x2583fd0
    AdjustInquisitionStartCharges();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
