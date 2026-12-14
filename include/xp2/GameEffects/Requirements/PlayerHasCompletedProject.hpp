#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasCompletedProject : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2380ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2380ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381090
    // XP2 declaration 0x23810f0
    virtual ~PlayerHasCompletedProject();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnProjectAdvancedEventHandle;  // 0x88
    GameCore::PlayerTypes m_PlayerId;  // 0x98
    GameCore::ProjectTypes m_Project;  // 0x9c
    GameEffects::ArgumentNumeric m_MinimumCompletions;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
