#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantFreeResourceVisibility : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236af20
    static const char * GetTypeName();
    // XP2 declaration 0x236af30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434530
    virtual ~GrantFreeResourceVisibility();
    // XP2 declaration 0x24e7050
    GrantFreeResourceVisibility();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
};

} // namespace xp2::GameEffects::Effects
