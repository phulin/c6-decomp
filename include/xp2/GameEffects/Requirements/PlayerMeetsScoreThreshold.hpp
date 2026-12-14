#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerMeetsScoreThreshold : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2387690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23876a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2387870
    // XP2 declaration 0x23878d0
    virtual ~PlayerMeetsScoreThreshold();
private:
    // XP2 declaration 0x23878f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2387a20
    int GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap);
    // XP2 declaration 0x2387a60
    void OnGameTurnIncremented();
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
    int m_iScoreLowestDifficulty;  // 0x98
    int m_iIncrementPerDifficulty;  // 0x9c
    int m_iExtraIncrementHighestDifficulty;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
