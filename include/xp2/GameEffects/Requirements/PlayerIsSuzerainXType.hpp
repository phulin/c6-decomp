#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSuzerainXType : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c0b00
    static const char * GetTypeName();
    // XP2 declaration 0x23c0b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c0c90
    // XP2 declaration 0x23c0d00
    virtual ~PlayerIsSuzerainXType();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceTokenEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x98
    GameCore::LeaderTypes m_eLeaderType;  // 0xa8
    int m_iAmount;  // 0xac
};

} // namespace xp2::GameEffects::Requirements
