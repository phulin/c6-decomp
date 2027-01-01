#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCompStompVictory.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380450
const char* PlayerHasCompStompVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY";
}

// Linux XP2 RVA 0x2380460
void PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380470
void PlayerHasCompStompVictory::PushTextArguments(LocalizedString& str) const {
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
        str.PushArgument(GetAICitiesCaptured(player));
        str.NameArgument(str.GetArgumentCount(), "AICitiesCaptured");
    }
    str.PushArgument(static_cast<int>(GameCore::City::Manager::GetNumOriginalAICities(true)));
    str.NameArgument(str.GetArgumentCount(), "TotalAICities");
    const auto& players = game->GetPlayerManager().GetAliveMajors();
    PlayerScoreVec scores;
    AddStatusIcon("CompStompIcon", playerID, str, players, GetAICitiesCaptured);
}

// Linux XP2 RVA 0x23806c0
bool PlayerHasCompStompVictory::OnInitialize(const RequirementParameters& parameters) {
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals_.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x24017c0
        [this](const int&) {
            OnGameTurnStarted();
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals_.OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x24018a0
        [this](GameCore::PlayerTypes, const GameCore::City::Instance*) {
            OnCityConquered();
        });
    }
    return true;
}

// Linux XP2 RVA 0x2380800
// Linux XP2 RVA 0x2380880
PlayerHasCompStompVictory::~PlayerHasCompStompVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnCityConqueredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23808a0
GameEffects::RequirementState PlayerHasCompStompVictory::Test() {
    auto* gameInterface = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (gameInterface) {
        auto* playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (!playerInterface)
            playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            const auto playerId = playerInterface->GetPlayerId();
            const auto* game = gameInterface->GetGame();
            if (game) {
                const auto& players = game->GetPlayerManager().GetAliveMajors();
                const bool aiPlayerAlive = std::any_of(players.begin(), players.end(),
                    // Linux XP2 RVA 0x24018b0
                    [](const GameCore::Player::Instance* player) { return player->IsAI(); });
                if (aiPlayerAlive)
                    return GameEffects::RequirementState::NotMet;

                const bool hasOurPlayer = std::any_of(players.begin(), players.end(),
                    // Linux XP2 RVA 0x24018c0
                    [&playerId](const GameCore::Player::Instance* player) {
                        return player->GetID() == playerId;
                    });
                if (hasOurPlayer) {
                    PlayerScoreVec player_points;
                    CalculatePoints(player_points, players, GetAICitiesCaptured);
                    FilterByHighestScore(player_points);
                    if (ContainsPlayer(player_points, playerId)) {
                        if (player_points.size() == 1)
                            return GameEffects::RequirementState::Met;
                    }
                    return ScoreTieBreaker(player_points, playerId);
                }
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

// Linux XP2 RVA 0x2380b70
void PlayerHasCompStompVictory::FilterByHighestScore(PlayerScoreVec& scores) const {
    const auto best = std::max_element(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x23f8f70
        [](const PlayerScoreVec::value_type& a, const PlayerScoreVec::value_type& b) {
            return std::get<1>(a) < std::get<1>(b);
        });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    const auto last = std::remove_if(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x24018e0
        [&high](PlayerScoreVec::value_type& row) { return std::get<1>(row) != high; });
    scores.erase(last, scores.end());
}

// Linux XP2 RVA 0x2380c10
bool PlayerHasCompStompVictory::ContainsPlayer(PlayerScoreVec& scores, GameCore::PlayerTypes player) const {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x24018f0
        [player](const PlayerScoreVec::value_type& row) { return std::get<0>(row)->GetID() == player; });
}

// Linux XP2 RVA 0x23805f0
void PlayerHasCompStompVictory::AddStatusIcon(const char* statusName,
    GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString& str,
    const GameCore::Player::List& aliveMajorPlayers,
    GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const {
    PlayerScoreVec points;
    auto state = GameEffects::SubRequirementState::InProgress;
    CalculatePoints(points, aliveMajorPlayers, scoringFunction);
    FilterByHighestScore(points);
    const bool leading = ContainsPlayer(points, localPlayerID);
    if (leading) {
        state = points.size() == 1 ? GameEffects::SubRequirementState::Completed
                                   : GameEffects::SubRequirementState::Tied;
    }
    str.PushArgument(GameEffects::SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), statusName);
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
                std::get<1>(*it) += std::get<1>(row);
            }
        });
}

// Linux XP2 RVA 0x2380c60
GameEffects::RequirementState PlayerHasCompStompVictory::ScoreTieBreaker(
    PlayerScoreVec& tiedPlayers, GameCore::PlayerTypes ownerPlayerID) {
    PlayerScoreVec scores;
    GameCore::Player::List tied;
    GameCore::Player::List::base_type& players = tied;
    std::for_each(tiedPlayers.begin(), tiedPlayers.end(),
        // Linux XP2 RVA 0x24019e0
        [&players](PlayerScoreVec::value_type& row) {
            players.push_back(std::get<0>(row));
        });

    CalculatePoints(scores, tied, GetCivScore);
    if (ContainsPlayer(scores, ownerPlayerID)) {
        if (scores.size() == 1) {
            return GameEffects::RequirementState::Met;
        } else {
            const auto first = std::min_element(scores.cbegin(), scores.cend(),
                // Linux XP2 RVA 0x23f8f80
                [](const PlayerScoreVec::value_type& a, const PlayerScoreVec::value_type& b) {
                    return std::get<0>(a)->GetID() < std::get<0>(b)->GetID();
                });
            if (first != scores.end() && std::get<0>(*first)->GetID() == ownerPlayerID) {
                return GameEffects::RequirementState::Met;
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23805d0
int PlayerHasCompStompVictory::GetAICitiesCaptured(const GameCore::Player::Instance* p) {
    return p->GetCities().GetAICitiesCaptured(true);
}

// Linux XP2 RVA 0x2380eb0
int PlayerHasCompStompVictory::GetCivScore(const GameCore::Player::Instance* p) {
    return p->GetScore();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCompStompVictory>> autoregPlayerHasCompStompVictory;

} // namespace
