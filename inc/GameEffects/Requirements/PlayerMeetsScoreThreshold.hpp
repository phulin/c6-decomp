#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/HandicapTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerMeetsScoreThreshold final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    int m_iScoreLowestDifficulty;
    int m_iIncrementPerDifficulty;
    int m_iExtraIncrementHighestDifficulty;
public:
    // XP2 declaration 0x2387870
    // XP2 declaration 0x23878d0
    virtual ~PlayerMeetsScoreThreshold();
    // XP2 declaration 0x2387680
    static const char * GetTypeName();
    // XP2 declaration 0x2387690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23876a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23878f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2387a60
    void OnGameTurnIncremented();
    // XP2 declaration 0x2387a20
    int GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap);
};

} // namespace GameEffects::Requirements
