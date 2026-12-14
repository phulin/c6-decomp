#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitDeathXTurnsAgo : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2396530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2396770
    // XP2 declaration 0x23967d0
    virtual ~UnitDeathXTurnsAgo();
private:
    // XP2 declaration 0x23967f0
    virtual GameEffects::RequirementState Test();
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnProgressed;  // 0x88
    int m_TurnDifference;  // 0x98
    bool m_bScale;  // 0x9c
    GameCore::GameSpeed_ScalingTypes m_eScalingType;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
