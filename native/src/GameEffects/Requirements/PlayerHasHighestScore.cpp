#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "FixedPointT.inl"
#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2382b50
void PlayerHasHighestScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23830e0
void PlayerHasHighestScore::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x2382c10
// Linux XP2 RVA 0x2382c70
PlayerHasHighestScore::~PlayerHasHighestScore() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2382b40
const char* PlayerHasHighestScore::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE";
}

// Linux XP2 RVA 0x2382b60
bool PlayerHasHighestScore::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2402610
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x2382ff0
void PlayerHasHighestScore::FilterByHighestScore(std::vector<PlayerScore>& scores) {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f9020
        [](const PlayerScore& a, const PlayerScore& b) {
            return std::get<1>(a) < std::get<1>(b);
        });
    if (best == scores.end()) return;
    const auto high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2402ed0
        [&high](PlayerScore& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2383080
bool PlayerHasHighestScore::ContainsPlayer(std::vector<PlayerScore>& scores, GameCore::PlayerTypes player) const {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2402ee0
        [player](const PlayerScore& row) { return std::get<0>(row)->GetID() == player; });
}

} // namespace GameEffects::Requirements
