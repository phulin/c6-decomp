#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class PlayerMeetsScoreThreshold : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2533730
    PlayerMeetsScoreThreshold() = default;
    // Linux XP2 RVA 0x2387680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD"; }
    explicit PlayerMeetsScoreThreshold(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~PlayerMeetsScoreThreshold() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    std::int32_t m_iScoreLowestDifficulty{};
    std::int32_t m_iIncrementPerDifficulty{};
    std::int32_t m_iExtraIncrementHighestDifficulty{};
    int GetRequiredScoreThisDifficulty(int);
    void OnGameTurnIncremented();
};

} // namespace GameEffects::Requirements
