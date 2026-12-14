#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAtWarAndHaveMet : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b7390
    static const char * GetTypeName();
    // XP2 declaration 0x23b73a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b7590
    // XP2 declaration 0x23b7640
    virtual ~PlayerAtWarAndHaveMet();
private:
    xp2::Type<"const int"> HAS_MET_AND_BEEN_TO_WAR;
    unsigned int m_modifierId;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayersMetHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
