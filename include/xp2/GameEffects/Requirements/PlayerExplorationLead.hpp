#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerExplorationLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237e750
    static const char * GetTypeName();
    // XP2 declaration 0x237e760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237e900
    // XP2 declaration 0x237e960
    virtual ~PlayerExplorationLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_ExplorationRatio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
