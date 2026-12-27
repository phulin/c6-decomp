#include "GameEffects/Requirements/TeamHasHighestScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "FixedPointT.inl"
#include "ASL/StdLib/Sort.inl"
#include "au/GameEffects/Requirements/TeamHasHighestScore.cpp.h"
#include <algorithm>
#include <iterator>
#include <map>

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

// Linux XP2 RVA 0x2393540
RequirementState TeamHasHighestScore::Test() {
    const auto& object = GetSubject();
    const auto* gameInterface = object->QueryInterface<IGameInterface>();
    const auto* teamInterface = object->QueryInterface<ITeamInterface>();
    if (gameInterface && teamInterface) {
        const auto team = teamInterface->GetTeam();
        const auto* game = gameInterface->GetGame();
        if (game) {
            const auto& majors = game->GetPlayerManager().GetAliveMajors();
            const bool hasOurTeam = std::any_of(majors.begin(), majors.end(),
                // Linux XP2 RVA 0x2408410
                [&team](const GameCore::Player::Instance* player) {
                    return player->GetTeam() == team;
                });
            if (hasOurTeam) {
                std::vector<TeamScore> scores;
                std::map<GameCore::TeamTypes, FixedPointT<8>> indexed;
                for (GameCore::Player::Instance * const& p : majors) {
                    indexed.emplace(p->GetTeam(), 0);
                }
                for (GameCore::Player::Instance * const& p : majors) {
                    const FixedPointT<8> score(p->GetScore());
                    indexed[p->GetTeam()] += score;
                }

                scores.reserve(majors.size());
                std::transform(indexed.begin(), indexed.end(), std::back_inserter(scores),
                    // Linux XP2 RVA 0x2408430
                    [](std::pair<GameCore::TeamTypes, FixedPointT<8>> entry) {
                        return TeamScore(entry.first, entry.second);
                    });
                FilterByHighestScore(scores);
                if (ContainsTeam(scores, team)) {
                    if (scores.size() == 1) return RequirementState::Met;

                    const auto& definitions = GameCore::Definitions::GetScoringLineItemDefinitions();
                    std::vector<const GameCore::Definition::ScoringLineItem*> tieBreakers(
                        definitions.begin(), definitions.end());
                    ASL::StdLib::Sort::sort(tieBreakers.begin(), tieBreakers.end(),
                        // Linux XP2 RVA 0x2408970
                        [](const GameCore::Definition::ScoringLineItem* const& a,
                           const GameCore::Definition::ScoringLineItem* const& b) {
                            return a->GetTieBreakerPriority() > b->GetTieBreakerPriority();
                        });

                    for (auto& item : tieBreakers) {
                        std::transform(scores.begin(), scores.end(), scores.begin(),
                            // Linux XP2 RVA 0x2408c90
                            [&majors, &team, &item](TeamScore& row) {
                                FixedPointT<8> score(0);
                                const auto id = std::get<0>(row);
                                const auto& players = majors;
                                auto player = players.begin();
                                const auto end = players.end();
                                for (; player != end; ++player) {
                                    if ((*player)->GetTeam() == team)
                                        score += FixedPointT<8>((*player)->GetScoring().GetRawScore(item));
                                }
                                return TeamScore(id, score);
                            });
                        FilterByHighestScore(scores);
                        if (!ContainsTeam(scores, team)) return RequirementState::NotMet;
                        if (scores.size() == 1) return RequirementState::Met;
                    }

                    const auto first = std::min_element(scores.cbegin(), scores.cend(),
                        // Linux XP2 RVA 0x23f9030
                        [](const TeamScore& a, const TeamScore& b) {
                            return std::get<0>(a) < std::get<0>(b);
                        });
                    if (first != scores.cend() && std::get<0>(*first) == team) return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TeamHasHighestScore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasHighestScore>> autoregTeamHasHighestScore;
}
