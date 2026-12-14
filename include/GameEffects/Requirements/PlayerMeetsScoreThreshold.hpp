#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements {

struct Scenario;

class PlayerMeetsScoreThreshold : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2533730
    PlayerMeetsScoreThreshold() = default;
    // Linux XP2 RVA 0x2387680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD"; }
    explicit PlayerMeetsScoreThreshold(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerMeetsScoreThreshold() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    std::int32_t m_iScoreLowestDifficulty{};
    std::int32_t m_iIncrementPerDifficulty{};
    std::int32_t m_iExtraIncrementHighestDifficulty{};
    int GetRequiredScoreThisDifficulty(int);
    void OnGameTurnIncremented();
};

} // namespace c6::requirements
