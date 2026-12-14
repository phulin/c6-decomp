#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerMetXTurnsAgo : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2387a70
    static const char * GetTypeName();
    // XP2 declaration 0x2387a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2387c60
    // XP2 declaration 0x2387ce0
    virtual ~PlayerMetXTurnsAgo();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnHasMetEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_TurnStartedEventHandle;  // 0x98
    int m_iTurnsAgo;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
