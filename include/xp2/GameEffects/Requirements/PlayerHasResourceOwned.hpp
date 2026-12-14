#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasResourceOwned : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23be400
    static const char * GetTypeName();
    // XP2 declaration 0x23be410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23be530
    // XP2 declaration 0x23be590
    virtual ~PlayerHasResourceOwned();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerResourcesChanged;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
