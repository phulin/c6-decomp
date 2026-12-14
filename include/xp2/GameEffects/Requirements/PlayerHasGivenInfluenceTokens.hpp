#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasGivenInfluenceTokens : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bd270
    static const char * GetTypeName();
    // XP2 declaration 0x23bd280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bd3c0
    // XP2 declaration 0x23bd420
    virtual ~PlayerHasGivenInfluenceTokens();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceTokenEventHandle;  // 0x88
    int m_MinimumTokens;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
