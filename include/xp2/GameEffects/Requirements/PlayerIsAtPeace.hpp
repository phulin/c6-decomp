#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsAtPeace : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23be650
    static const char * GetTypeName();
    // XP2 declaration 0x23be660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23be940
    // XP2 declaration 0x23bea10
    virtual ~PlayerIsAtPeace();
private:
    int m_minNumberTurns;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerMetHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartedHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
