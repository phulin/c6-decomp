#pragma once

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
};

} // namespace c6::requirements
