#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerBanResource : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d2b00
    static const char * GetTypeName();
    // XP2 declaration 0x23d2b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437cc0
    virtual ~AdjustPlayerBanResource();
    // XP2 declaration 0x25fbef0
    AdjustPlayerBanResource();
private:
    GameCore::ResourceTypes m_Resource;  // 0x8
};

} // namespace xp2::GameEffects::Effects
