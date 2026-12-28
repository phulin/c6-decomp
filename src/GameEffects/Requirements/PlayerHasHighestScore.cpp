#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "au/GameEffects/Requirements/PlayerHasHighestScore.cpp.h"
#include <algorithm>
#include <iterator>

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
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2402610
        [this](GameCore::Player::Instance* const&) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x2382c90
RequirementState PlayerHasHighestScore::Test() {
    auto* gameInterface = GetContext()->QueryInterface<IGameInterface>();
    if (gameInterface) {
        auto* playerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
        if (!playerInterface)
            playerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
        if (playerInterface) {
            auto playerId = playerInterface->GetPlayerId();
            const auto* game = gameInterface->GetGame();
            if (game) {
                const auto& players = game->GetPlayerManager().GetAliveMajors();
                const bool hasOurPlayer = std::any_of(players.begin(), players.end(),
                    // Linux XP2 RVA 0x2402620
                    [&playerId](const GameCore::Player::Instance* candidate) {
                        return candidate->GetID() == playerId;
                    });
                if (hasOurPlayer) {
                    std::vector<PlayerScore> scores;
                    scores.reserve(players.size());
                    std::transform(players.begin(), players.end(), std::back_inserter(scores),
                        // Linux XP2 RVA 0x2402640
                        [](const GameCore::Player::Instance* candidate) {
                            return std::tuple<const GameCore::Player::Instance*, int>(
                                candidate, candidate->GetScore());
                        });
                    FilterByHighestScore(scores);
                    if (ContainsPlayer(scores, playerId)) {
                        if (scores.size() == 1) {
                            return RequirementState::Met;
                        } else {
                            const auto& definitions = GameCore::Definitions::GetScoringLineItemDefinitions();
                            std::vector<const GameCore::Definition::ScoringLineItem*> sorted(
                                definitions.begin(), definitions.end());
                            ASL::StdLib::Sort::sort(sorted.begin(), sorted.end(),
                                // Linux XP2 RVA 0x2402b80
                                [](const GameCore::Definition::ScoringLineItem* const& a,
                                   const GameCore::Definition::ScoringLineItem* const& b) {
                                    return a->GetTieBreakerPriority() > b->GetTieBreakerPriority();
                                });

                            for (auto& lineItem : sorted) {
                                std::transform(scores.begin(), scores.end(), scores.begin(),
                                    // Linux XP2 RVA 0x2402ea0
                                    [&lineItem](PlayerScore& row) {
                                        const auto* candidate = std::get<0>(row);
                                        return std::tuple<const GameCore::Player::Instance*, int>(
                                            candidate, candidate->GetScoring().GetRawScore(lineItem));
                                    });
                                FilterByHighestScore(scores);
                                if (ContainsPlayer(scores, playerId)) {
                                    if (scores.size() == 1) return RequirementState::Met;
                                } else {
                                    return RequirementState::NotMet;
                                }
                            }

                            const auto first = std::min_element(scores.cbegin(), scores.cend(),
                                // Linux XP2 RVA 0x23f8ff0
                                [](const PlayerScore& a, const PlayerScore& b) {
                                    return std::get<0>(a)->GetID() < std::get<0>(b)->GetID();
                                });
                            if (first != scores.cend() && std::get<0>(*first)->GetID() == playerId)
                                return RequirementState::Met;
                        }
                    }
                }
            }
        }
    }
    return RequirementState::NotMet;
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasHighestScore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestScore>> autoregPlayerHasHighestScore;
}
