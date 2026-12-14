#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasResourceVisibility : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2384ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2384ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2385000
    // XP2 declaration 0x2385060
    virtual ~PlayerHasResourceVisibility();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerResourceVisibilityChanged;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
