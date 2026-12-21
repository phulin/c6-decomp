#include "GameEffects/Requirements/PlayerHasGoldenHordeVictory.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2381f90
void PlayerHasGoldenHordeVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2382a60
void PlayerHasGoldenHordeVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2382680
// Linux XP2 RVA 0x23826e0
PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2381f80
const char* PlayerHasGoldenHordeVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY";
}

// Linux XP2 RVA 0x23825d0
bool PlayerHasGoldenHordeVictory::OnInitialize(const RequirementParameters& parameters) {
    m_OnGameTurnIncrementedEventHandle = parameters.GameEffects.GetSignals().OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2402400
        [this](const int&) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x23822c0
int PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(const GameCore::Player::Instance* p) {
    return p->GetStats().GetBarbariansKilled();
}

// Linux XP2 RVA 0x23822d0
int PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(const GameCore::Player::Instance* p) {
    return p->GetStats().GetBarbarianCampsCleared();
}

// Linux XP2 RVA 0x23822e0
int PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumUnpillagedImprovements();
}

// Linux XP2 RVA 0x23823c0
int PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(const GameCore::Player::Instance* p) {
    return GetBarbariansKilledNum(p);
}

// Linux XP2 RVA 0x23823d0
int PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(const GameCore::Player::Instance* p) {
    return static_cast<int>(3u * GetBarbariansCampsClearedNum(p));
}

// Linux XP2 RVA 0x23823e0
int PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(const GameCore::Player::Instance* p) {
    return static_cast<int>(5u * GetUnpillagedImprovementNum(p));
}

// Linux XP2 RVA 0x2382a50
int PlayerHasGoldenHordeVictory::GetPlayerScore(const GameCore::Player::Instance* p) {
    return p->GetScore();
}

// Linux XP2 RVA 0x23824e0
void PlayerHasGoldenHordeVictory::FilterByHighestScore(PlayerScoreVec& scores) const {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f8fe0
        [](const PlayerScoreVec::value_type& a, const PlayerScoreVec::value_type& b) {
            return std::get<1>(a) < std::get<1>(b);
        });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    scores.erase(std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2402440
        [&high](PlayerScoreVec::value_type& row) { return std::get<1>(row) != high; }), scores.end());
}

// Linux XP2 RVA 0x2382580
bool PlayerHasGoldenHordeVictory::ContainsPlayer(PlayerScoreVec& scores, GameCore::PlayerTypes player) const {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2402450
        [player](const PlayerScoreVec::value_type& row) { return std::get<0>(row)->GetID() == player; });
}

// Linux XP2 RVA 0x23823f0
void PlayerHasGoldenHordeVictory::CalculatePoints(PlayerScoreVec& points,
    const GameCore::Player::List& players, GetHordeScoreFunction metric) const {
    PlayerScoreVec scores;
    scores.reserve(players.size());
    std::transform(players.begin(), players.end(), std::back_inserter(scores),
        // Linux XP2 RVA 0x2402470
        [&metric](GameCore::Player::Instance* player) { return std::make_tuple(player, metric(player)); });
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2382b00
void PlayerHasGoldenHordeVictory::AwardPoints(PlayerScoreVec& points,
    PlayerScoreVec& scores) const {
    std::for_each(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x2402490
        [&points](PlayerScoreVec::value_type& row) {
            const auto it = std::find_if(points.begin(), points.end(),
                // Linux XP2 RVA 0x2402530
                [&row](const PlayerScoreVec::value_type& other) {
                    return std::get<0>(other) == std::get<0>(row);
                });
            if (it == points.end()) {
                points.push_back(std::make_tuple(std::get<0>(row), std::get<1>(row)));
            }
            else std::get<1>(*it) = static_cast<int>(static_cast<unsigned>(std::get<1>(*it)) + std::get<1>(row));
        });
}

} // namespace GameEffects::Requirements
