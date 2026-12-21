#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380460
void PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

// Linux XP2 RVA 0x2380800
// Linux XP2 RVA 0x2380880
PlayerHasCompStompVictory::~PlayerHasCompStompVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2380450
const char* PlayerHasCompStompVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY";
}

// Linux XP2 RVA 0x23806c0
bool PlayerHasCompStompVictory::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24017c0
        [this](const int&) {
            OnGameTurnStarted();
        });
    m_OnCityConqueredEventHandle = parameters.GameEffects.GetSignals().OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x24018a0
        [this](GameCore::PlayerTypes, const GameCore::City::Instance*) {
            OnCityConquered();
        });
    return true;
}

// Linux XP2 RVA 0x23805d0
int PlayerHasCompStompVictory::GetAICitiesCaptured(const GameCore::Player::Instance* p) {
    return p->GetCities().GetAICitiesCaptured(true);
}

// Linux XP2 RVA 0x2380eb0
int PlayerHasCompStompVictory::GetCivScore(const GameCore::Player::Instance* p) {
    return p->GetScore();
}

// Linux XP2 RVA 0x2380b70
void PlayerHasCompStompVictory::FilterByHighestScore(PlayerScoreVec& scores) const {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f8f70
        [](const PlayerScoreVec::value_type& a, const PlayerScoreVec::value_type& b) {
            return std::get<1>(a) < std::get<1>(b);
        });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x24018e0
        [&high](PlayerScoreVec::value_type& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2380c10
bool PlayerHasCompStompVictory::ContainsPlayer(PlayerScoreVec& scores, GameCore::PlayerTypes player) const {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x24018f0
        [player](const PlayerScoreVec::value_type& row) { return std::get<0>(row)->GetID() == player; });
}

// Linux XP2 RVA 0x2380a80
void PlayerHasCompStompVictory::CalculatePoints(PlayerScoreVec& points,
    const GameCore::Player::List& players, GetCompStompScoreFunction metric) const {
    PlayerScoreVec scores;
    scores.reserve(players.size());
    std::transform(players.begin(), players.end(), std::back_inserter(scores),
        // Linux XP2 RVA 0x2401910
        [&metric](GameCore::Player::Instance* player) { return std::make_tuple(player, metric(player)); });
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2380e70
void PlayerHasCompStompVictory::AwardPoints(PlayerScoreVec& points,
    PlayerScoreVec& scores) const {
    std::for_each(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2401930
        [&points](PlayerScoreVec::value_type& row) {
            const auto it = std::find_if(points.begin(), points.end(),
                // Linux XP2 RVA 0x24019d0
                [&row](const PlayerScoreVec::value_type& other) {
                    return std::get<0>(other) == std::get<0>(row);
                });
            if (it == points.end()) {
                points.push_back(std::make_tuple(std::get<0>(row), std::get<1>(row)));
            } else {
                std::get<1>(*it) = static_cast<int>(static_cast<unsigned>(std::get<1>(*it)) + std::get<1>(row));
            }
        });
}

} // namespace GameEffects::Requirements
