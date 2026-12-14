#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsAtPeaceWithAllMajors : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bec40
    static const char * GetTypeName();
    // XP2 declaration 0x23bec50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bee00
    // XP2 declaration 0x23beeb0
    virtual ~PlayerIsAtPeaceWithAllMajors();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerMetHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
