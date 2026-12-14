#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerMeetsScoreThreshold : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2533730
    PlayerMeetsScoreThreshold() = default;
    // Linux XP2 RVA 0x2387680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    std::int32_t m_iScoreLowestDifficulty{};
    std::int32_t m_iIncrementPerDifficulty{};
    std::int32_t m_iExtraIncrementHighestDifficulty{};

public:
    // XP2 declaration 0x2387690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23876a0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2387870
    // XP2 declaration 0x23878d0
    void Destruct();
    // XP2 declaration 0x23878f0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2387a20
    int GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap);
    // XP2 declaration 0x2387a60
    void OnGameTurnIncremented();
};

} // namespace c6::requirements
