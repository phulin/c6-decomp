#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerNoCapResource : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d3e20
    static const char * GetTypeName();
    // XP2 declaration 0x23d3e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437ec0
    virtual ~AdjustPlayerNoCapResource();
    // XP2 declaration 0x2601050
    AdjustPlayerNoCapResource();
private:
    GameCore::ResourceTypes m_Resource;  // 0x8
};

} // namespace xp2::GameEffects::Effects
