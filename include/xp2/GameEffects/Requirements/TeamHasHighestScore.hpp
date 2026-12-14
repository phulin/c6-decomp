#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasHighestScore : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23932b0
    static const char * GetTypeName();
    // XP2 declaration 0x23932c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393520
    virtual ~TeamHasHighestScore();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnStartedEventHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnEndedEventHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
