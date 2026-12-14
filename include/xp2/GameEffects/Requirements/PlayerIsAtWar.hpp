#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsAtWar : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bf000
    static const char * GetTypeName();
    // XP2 declaration 0x23bf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bf1a0
    // XP2 declaration 0x23bf220
    virtual ~PlayerIsAtWar();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    GameCore::PlayerTypes m_Player;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
