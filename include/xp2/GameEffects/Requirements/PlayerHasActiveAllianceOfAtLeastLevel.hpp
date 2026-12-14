#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasActiveAllianceOfAtLeastLevel : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bbbb0
    // XP2 declaration 0x23bbc60
    virtual ~PlayerHasActiveAllianceOfAtLeastLevel();
    // XP2 declaration 0x23bbc80
    static const char * GetTypeName();
    // XP2 declaration 0x23bbc90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_Level;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceEndedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceDeclaredHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceLeveledHandle;  // 0xb0
};

} // namespace xp2::GameEffects::Requirements
