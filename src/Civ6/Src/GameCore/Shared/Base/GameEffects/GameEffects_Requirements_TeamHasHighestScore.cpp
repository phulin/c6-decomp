#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasHighestScore.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasHighestScore>> autoregTeamHasHighestScore;
}
