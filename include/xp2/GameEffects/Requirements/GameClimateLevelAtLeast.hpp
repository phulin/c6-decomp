#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameClimateLevelAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f2530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f2680
    // XP2 declaration 0x23f26e0
    virtual ~GameClimateLevelAtLeast();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnStarted;  // 0x88
    int m_iClimateLevel;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
