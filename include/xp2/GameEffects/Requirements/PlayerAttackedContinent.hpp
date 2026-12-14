#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAttackedContinent : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b7f10
    static const char * GetTypeName();
    // XP2 declaration 0x23b7f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b7fe0
    // XP2 declaration 0x23b8040
    virtual ~PlayerAttackedContinent();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
