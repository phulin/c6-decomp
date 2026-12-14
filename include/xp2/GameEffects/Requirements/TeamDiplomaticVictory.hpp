#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamDiplomaticVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f3e40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f40d0
    virtual ~TeamDiplomaticVictory();
    // XP2 declaration 0x23f4230
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    GameCore::TeamTypes m_Team;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnDiplomaticVPEarnedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
