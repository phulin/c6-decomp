#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAtWarWithNeighbor : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b7b80
    static const char * GetTypeName();
    // XP2 declaration 0x23b7b90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b7ce0
    // XP2 declaration 0x23b7d60
    virtual ~PlayerAtWarWithNeighbor();
private:
    xp2::Type<"GameCore::Message::Handle"> m_onWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_onPeaceDeclaredHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
