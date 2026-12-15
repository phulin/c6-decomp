#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25250c0
PlayerHasHighestScore::PlayerHasHighestScore(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2382b50
void PlayerHasHighestScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2382b60
bool PlayerHasHighestScore::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2402610
        [this](int) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x2382c10
// Linux XP2 RVA 0x2382c70
PlayerHasHighestScore::~PlayerHasHighestScore() { Disconnect(handles_); }

// Linux XP2 RVA 0x2382c90
GameEffects::RequirementState PlayerHasHighestScore::Test() {
    if (!data_.IsGame(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto owner = data_.Player(GetSubject());
    if (!owner) return GameEffects::RequirementState::NotMet;
    const auto& majors = data_.world.game.GetAliveMajors();
    if (std::ranges::find(majors, *owner) == majors.end()) return GameEffects::RequirementState::NotMet;
    FixedScores scores;
    for (int p : majors) scores.emplace_back(p, FixedPointT<8>{data_.world.GetScore(p)});
    FilterByHighestScore(scores);
    if (!ContainsPlayer(scores, *owner)) return GameEffects::RequirementState::NotMet;
    if (scores.size() == 1) return GameEffects::RequirementState::Met;
    std::vector<const GameCore::Definition::ScoringLineItem*> items;
    for (const auto& item : data_.world.tie_breakers) items.push_back(&item);
    std::ranges::sort(items, std::greater{}, &GameCore::Definition::ScoringLineItem::GetTieBreakerPriority);
    for (const auto* item : items) {
        for (auto& [p, value] : scores) value = data_.world.GetScoring(p).GetRawScore(*item);
        FilterByHighestScore(scores);
        if (!ContainsPlayer(scores, *owner)) return GameEffects::RequirementState::NotMet;
        if (scores.size() == 1) return GameEffects::RequirementState::Met;
    }
    return std::ranges::min_element(scores, {}, &FixedScores::value_type::first)->first == *owner
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2382ff0
void PlayerHasHighestScore::FilterByHighestScore(FixedScores& scores) const {
    const auto best = std::ranges::max_element(scores, {}, [](auto row) { return row.second.raw; });
    if (best != scores.end())
        std::erase_if(scores, [high = best->second](auto row) { return row.second != high; });
}

// Linux XP2 RVA 0x2383080
bool PlayerHasHighestScore::ContainsPlayer(const FixedScores& scores, int player) const {
    return std::ranges::find(scores, player, &FixedScores::value_type::first) != scores.end();
}

// Linux XP2 RVA 0x23830e0
void PlayerHasHighestScore::OnGameTurnIncremented() { Invalidate(); }

} // namespace GameEffects::Requirements
