#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDisableSettling : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a4930
    static const char * GetTypeName();
    // XP2 declaration 0x23a4940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435dc0
    virtual ~AdjustDisableSettling();
    // XP2 declaration 0x2581930
    AdjustDisableSettling();
private:
    bool m_bDisable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
