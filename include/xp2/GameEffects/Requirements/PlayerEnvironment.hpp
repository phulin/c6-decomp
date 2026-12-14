#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerEnvironment : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237db30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237db40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x237ddb0
    // XP2 declaration 0x237de10
    virtual ~PlayerEnvironment();
private:
    // XP2 declaration 0x237de30
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237df40
    void OnTurnStarted(const GameEffects::PlayerReference player);
    int m_iPlotFeatureRemovedValue;  // 0x88
    int m_iNationalParkConstructedValue;  // 0x8c
    int m_iForestPlacedValue;  // 0x90
    int m_iOveralExploitationScoreThreshold;  // 0x94
    bool m_bBelowThreshold;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
