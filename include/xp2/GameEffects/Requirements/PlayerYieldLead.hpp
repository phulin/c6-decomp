#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerYieldLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2389a30
    static const char * GetTypeName();
    // XP2 declaration 0x2389a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2389c10
    // XP2 declaration 0x2389c70
    virtual ~PlayerYieldLead();
private:
    GameCore::YieldTypes m_YieldType;  // 0x88
    int m_MinimumDelta;  // 0x8c
    float m_YieldRatio;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
