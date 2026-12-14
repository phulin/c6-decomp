#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSuzerain : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c0610
    static const char * GetTypeName();
    // XP2 declaration 0x23c0620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c0870
    // XP2 declaration 0x23c0940
    virtual ~PlayerIsSuzerain();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceTokenEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceStartedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceEndedHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnAllianceLeveledHandle;  // 0xb8
    int m_MinimumTokens;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements
