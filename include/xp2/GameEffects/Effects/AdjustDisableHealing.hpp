#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDisableHealing : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a45e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a45f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435d60
    virtual ~AdjustDisableHealing();
    // XP2 declaration 0x2580910
    AdjustDisableHealing();
private:
    bool m_bDisable;  // 0x8
    bool m_bForeign;  // 0x9
};

} // namespace xp2::GameEffects::Effects
