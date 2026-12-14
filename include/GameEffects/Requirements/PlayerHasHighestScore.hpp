#pragma once

#include "FixedPointT.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/Requirements/ScenarioVictory.hpp"

#include <tuple>
#include <vector>

namespace GameEffects::Requirements {

class PlayerHasHighestScore final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x25250c0
    explicit PlayerHasHighestScore(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2382b40
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE"; }
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~PlayerHasHighestScore() override;
    GameEffects::RequirementState Test() override;
    using FixedScores = std::vector<std::pair<int, FixedPointT<8>>>;
    void FilterByHighestScore(FixedScores&) const;
    bool ContainsPlayer(const FixedScores&, int player) const;
    void OnGameTurnIncremented();
};

} // namespace GameEffects::Requirements
