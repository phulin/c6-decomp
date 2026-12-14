#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamDominationVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c9040
    static const char * GetTypeName();
    // XP2 declaration 0x23c9050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c95d0
    virtual ~TeamDominationVictory();
private:
    GameCore::TeamTypes m_Team;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityRazedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
