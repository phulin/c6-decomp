#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerCivilized : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237c700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237c980
    // XP2 declaration 0x237c9e0
    virtual ~PlayerCivilized();
private:
    int m_iClearedBanditCampValue;  // 0x88
    int m_iIgnoredBanditCampValue;  // 0x8c
    int m_iCampToCityDistanceThreshold;  // 0x90
    int m_iTotalScoreThreshold;  // 0x94
    bool m_bBelowThreshold;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
