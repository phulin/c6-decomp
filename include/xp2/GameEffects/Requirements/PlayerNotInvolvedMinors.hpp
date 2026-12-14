#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerNotInvolvedMinors : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c19c0
    static const char * GetTypeName();
    // XP2 declaration 0x23c19d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c1bb0
    // XP2 declaration 0x23c1c60
    virtual ~PlayerNotInvolvedMinors();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceToken;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
