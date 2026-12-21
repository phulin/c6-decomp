#include "GameEffects/Requirements/TeamHasHighestScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "FixedPointT.inl"
#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23932b0
const char * TeamHasHighestScore::GetTypeName() { return "REQUIREMENT_TEAM_HAS_HIGHEST_SCORE"; }

// Linux XP2 RVA 0x23932c0
void TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2393ad0
void TeamHasHighestScore::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x2393470
// Linux XP2 RVA 0x2393520
TeamHasHighestScore::~TeamHasHighestScore() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnGameTurnStartedEventHandle.Unsubscribe();
    m_OnGameTurnEndedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23932d0
bool TeamHasHighestScore::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2408320
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    // Linux XP2 RVA 0x2408400
    const auto changed = [this](unsigned int) {
        OnGameTurnIncremented();
    };
    m_OnGameTurnStartedEventHandle = signals.OnGameTurnStarted.Subscribe(changed);
    m_OnGameTurnEndedEventHandle = signals.OnGameTurnEnded.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23939e0
void TeamHasHighestScore::FilterByHighestScore(std::vector<TeamScore>& scores) {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f9040
        [](const TeamScore& a, const TeamScore& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const auto high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2408d60
        [&high](TeamScore& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2393a70
bool TeamHasHighestScore::ContainsTeam(std::vector<TeamScore>& scores, GameCore::TeamTypes team) const {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2408d70
        [team](const TeamScore& row) { return std::get<0>(row) == team; });
}

} // namespace GameEffects::Requirements
