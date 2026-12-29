#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasHighestScore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasHighestScore>> autoregPlayerHasHighestScore;
}
