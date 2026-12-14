#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasResourceImproved : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f3090
    static const char * GetTypeName();
    // XP2 declaration 0x23f30a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f31c0
    // XP2 declaration 0x23f3220
    virtual ~PlayerHasResourceImproved();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerResourcesChanged;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
