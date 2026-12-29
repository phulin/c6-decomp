#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasGoldenHordeVictory.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasGoldenHordeVictory.cpp.h"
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
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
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

// Linux XP2 RVA 0x23822f0
void PlayerHasGoldenHordeVictory::AddStatusIcon(const char* statusName,
    GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString& str,
    const GameCore::Player::List& aliveMajorPlayers,
    GetHordeScoreFunction scoringFunction) const {
    PlayerScoreVec points;
    CalculatePoints(points, aliveMajorPlayers, scoringFunction);
    FilterByHighestScore(points);
    auto state = GameEffects::SubRequirementState::InProgress;
    if (ContainsPlayer(points, localPlayerID)) {
        state = points.size() == 1 ? GameEffects::SubRequirementState::Completed
                                   : GameEffects::SubRequirementState::Tied;
    }
    str.PushArgument(GameEffects::SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), statusName);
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

// Linux XP2 RVA 0x2382700
GameEffects::RequirementState PlayerHasGoldenHordeVictory::Test() {
    GameEffects::IGameInterface* gameInterface = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (gameInterface) {
        GameEffects::IPlayerInterface* playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (!playerInterface) playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            auto playerID = playerInterface->GetPlayerId();
            const GameCore::Game::Instance* game = gameInterface->GetGame();
            if (game) {
                const auto& players = game->GetPlayerManager().GetAliveMajors();
                const bool hasOurPlayer = std::any_of(players.begin(), players.end(),
                    // Linux XP2 RVA 0x2402410
                    [&playerID](const GameCore::Player::Instance* player) {
                        return player->GetID() == playerID;
                    });
                if (hasOurPlayer) {
                    PlayerScoreVec points;
                    CalculatePoints(points, players, GetBarbariansKilledScore);
                    CalculatePoints(points, players, GetBarbariansCampsClearedScore);
                    CalculatePoints(points, players, GetUnpillagedImprovementScore);
                    FilterByHighestScore(points);
                    if (ContainsPlayer(points, playerID)) {
                        if (points.size() == 1) {
                            return GameEffects::RequirementState::Met;
                        } else {
                            PlayerScoreVec scores;
                            GameCore::Player::List tied;
                            GameCore::Player::List::base_type& tiedPlayers = tied;
                            std::for_each(points.begin(), points.end(),
                                // Linux XP2 RVA 0x2402430
                                [&tiedPlayers](PlayerScoreVec::value_type& row) {
                                    tiedPlayers.push_back(std::get<0>(row));
                                });

                            CalculatePoints(scores, tied, GetPlayerScore);
                            if (ContainsPlayer(scores, playerID)) {
                                // XP2 checks the original points again after calculating tie scores.
                                if (points.size() == 1) {
                                    return GameEffects::RequirementState::Met;
                                } else {
                                    const auto first = std::min_element(scores.cbegin(), scores.cend(),
                                        // Linux XP2 RVA 0x23f8fb0
                                        [](const PlayerScoreVec::value_type& a,
                                           const PlayerScoreVec::value_type& b) {
                                            return std::get<0>(a)->GetID() < std::get<0>(b)->GetID();
                                        });
                                    if (first != scores.cend()
                                        && std::get<0>(*first)->GetID() == playerID)
                                        return GameEffects::RequirementState::Met;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2381fa0
void PlayerHasGoldenHordeVictory::PushTextArguments(LocalizedString& str) const {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto& subject = GetSubject();
    auto* view = subject->QueryInterface<IPlayerInterface>();
    if (!view) view = subject->QueryInterface<IPlayerInterface>();
    if (!view) return;
    const auto playerID = view->GetPlayerId();
    const auto* game = context->GetGame();
    if (!game) return;
    if (auto* player = view->EditPlayer()) {
        str.PushArgument(GetBarbariansKilledNum(player));
        str.NameArgument(str.GetArgumentCount(), "BarbsKilled");
        str.PushArgument(GetBarbariansCampsClearedNum(player));
        str.NameArgument(str.GetArgumentCount(), "BarbCamps");
        str.PushArgument(GetUnpillagedImprovementNum(player));
        str.NameArgument(str.GetArgumentCount(), "UnpillagedNum");
    }
    const auto& players = game->GetPlayerManager().GetAliveMajors();
    PlayerScoreVec points;
    AddStatusIcon("BarbsKilledIcon", playerID, str, players, GetBarbariansKilledScore);
    AddStatusIcon("BarbCampsIcon", playerID, str, players, GetBarbariansCampsClearedScore);
    AddStatusIcon("UnpillagedIcon", playerID, str, players, GetUnpillagedImprovementScore);
    CalculatePoints(points, players, GetBarbariansKilledScore);
    CalculatePoints(points, players, GetBarbariansCampsClearedScore);
    CalculatePoints(points, players, GetUnpillagedImprovementScore);
    int score = 0;
    for (auto row = points.begin(); row != points.end(); ++row) {
        if (std::get<0>(*row)->GetID() == playerID) {
            score = std::get<1>(*row);
            break;
        }
    }
    str.PushArgument(score);
    str.NameArgument(str.GetArgumentCount(), "VictoryPoints");
    FilterByHighestScore(points);
    const bool leading = ContainsPlayer(points, playerID);
    auto state = SubRequirementState::InProgress;
    if (leading) state = points.size() == 1 ? SubRequirementState::Completed : SubRequirementState::Tied;
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "VictoryStatusIcon");
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGoldenHordeVictory>> autoregPlayerHasGoldenHordeVictory;
}
