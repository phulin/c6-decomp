#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerFreeResourceExtracted : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23dcef0
    static const char * GetTypeName();
    // XP2 declaration 0x23dcf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438ba0
    virtual ~GrantPlayerFreeResourceExtracted();
    // XP2 declaration 0x261f520
    GrantPlayerFreeResourceExtracted();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
