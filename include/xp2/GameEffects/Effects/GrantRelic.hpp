#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRelic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236cf20
    static const char * GetTypeName();
    // XP2 declaration 0x236cf30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434860
    virtual ~GrantRelic();
    // XP2 declaration 0x24ee9e0
    GrantRelic();
private:
    int m_Amount;  // 0x8
    GameCore::RelicSource m_eRelicSource;  // 0xc
};

} // namespace xp2::GameEffects::Effects
