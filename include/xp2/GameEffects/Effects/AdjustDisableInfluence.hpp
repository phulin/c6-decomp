#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDisableInfluence : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a4730
    static const char * GetTypeName();
    // XP2 declaration 0x23a4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435d80
    virtual ~AdjustDisableInfluence();
    // XP2 declaration 0x2580e70
    AdjustDisableInfluence();
private:
    bool m_bDisable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
