#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsSuzerainOfX : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2386de0
    // XP2 declaration 0x2386e50
    virtual ~PlayerIsSuzerainOfX();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceTokenEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x98
    GameCore::LeaderTypes m_eLeaderType;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
