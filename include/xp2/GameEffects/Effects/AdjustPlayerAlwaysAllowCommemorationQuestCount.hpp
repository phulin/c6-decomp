#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerAlwaysAllowCommemorationQuestCount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a5a70
    static const char * GetTypeName();
    // XP2 declaration 0x23a5a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f90
    virtual ~AdjustPlayerAlwaysAllowCommemorationQuestCount();
    // XP2 declaration 0x2586010
    AdjustPlayerAlwaysAllowCommemorationQuestCount();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
