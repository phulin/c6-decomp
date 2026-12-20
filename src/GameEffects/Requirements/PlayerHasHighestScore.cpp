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
    const auto majors = AliveMajors();
    if (!std::ranges::any_of(majors,
        // Linux XP2 RVA 0x2402620
        [&owner](const auto* p) { return p->GetID() == *owner; }))
        return GameEffects::RequirementState::NotMet;
    FixedScores scores;
    scores.reserve(majors.size());
    std::ranges::transform(majors, std::back_inserter(scores),
        // Linux XP2 RVA 0x2402640
        [this](const auto* p) { return std::tuple{p, data_.world.GetScore(p->GetID())}; });
    FilterByHighestScore(scores);
    if (!ContainsPlayer(scores, *owner)) return GameEffects::RequirementState::NotMet;
    if (scores.size() == 1) return GameEffects::RequirementState::Met;
    std::vector<const GameCore::Definition::ScoringLineItem*> items;
    for (const auto& item : data_.world.tie_breakers) items.push_back(&item);
    std::ranges::sort(items,
        // Linux XP2 RVA 0x2402b80
        [](const auto* a, const auto* b) { return a->GetTieBreakerPriority() > b->GetTieBreakerPriority(); });
    for (const auto* item : items) {
        std::ranges::transform(scores, scores.begin(),
            // Linux XP2 RVA 0x2402ea0
            [this, item](const auto& row) {
                const auto* p = std::get<0>(row);
                return std::tuple{p, data_.world.GetScoring(p->GetID()).GetRawScore(*item)};
            });
        FilterByHighestScore(scores);
        if (!ContainsPlayer(scores, *owner)) return GameEffects::RequirementState::NotMet;
        if (scores.size() == 1) return GameEffects::RequirementState::Met;
    }
    const auto first = std::ranges::min_element(scores,
        // Linux XP2 RVA 0x23f8ff0
        [](const auto& a, const auto& b) { return std::get<0>(a)->GetID() < std::get<0>(b)->GetID(); });
    return std::get<0>(*first)->GetID() == *owner
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2382ff0
void PlayerHasHighestScore::FilterByHighestScore(FixedScores& scores) const {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f9020
        [](const auto& a, const auto& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const auto high = std::get<1>(*best);
    std::erase_if(scores,
        // Linux XP2 RVA 0x2402ed0
        [&high](const auto& row) { return std::get<1>(row) != high; });
}

// Linux XP2 RVA 0x2383080
bool PlayerHasHighestScore::ContainsPlayer(const FixedScores& scores, int player) const {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x2402ee0
        [player](const auto& row) { return std::get<0>(row)->GetID() == player; });
}

// Linux XP2 RVA 0x23830e0
void PlayerHasHighestScore::OnGameTurnIncremented() { Invalidate(); }

} // namespace GameEffects::Requirements
