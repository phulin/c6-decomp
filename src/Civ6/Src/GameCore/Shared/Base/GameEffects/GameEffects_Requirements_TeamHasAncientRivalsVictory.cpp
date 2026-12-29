#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasAncientRivalsVictory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameEffects/Requirements/Victory/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
namespace GameEffects::Requirements::Victory {
inline int GetScoreForTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    int result = -1;
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        const auto* members = std::get<0>(*it);
        const auto currentTeam = GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members);
        if (currentTeam == team) {
            result = std::get<1>(*it);
            break;
        }
    }
    return result;
}
}
namespace GameEffects::Requirements::Victory {
inline bool ContainsTeam(TeamScoreVec& scores, GameCore::TeamTypes team) {
    return std::any_of(scores.begin(), scores.end(),
        // Linux XP2 RVA 0x240a150
        [team](const TeamScoreVec::value_type& row) {
            const auto* members = std::get<0>(row);
            return GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members) == team;
        });
}
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23922b0
void TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23932a0
void TeamHasAncientRivalsVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2392d40
// Linux XP2 RVA 0x2392da0
TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23922a0
const char* TeamHasAncientRivalsVictory::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY";
}

// Linux XP2 RVA 0x2392c90
bool TeamHasAncientRivalsVictory::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2408240
        [this](const int&) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x23928b0
int TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance* p) {
    return p->EditVisibility().GetNumRevealedHexes();
}

// Linux XP2 RVA 0x23928c0
int TeamHasAncientRivalsVictory::GetNumTilesPillaged(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumtTilesPillaged();
}

// Linux XP2 RVA 0x23928d0
int TeamHasAncientRivalsVictory::GetNumCivicsCompleted(const GameCore::Player::Instance* p) {
    return p->GetCulture().GetNumCivicsCompleted(false);
}

// Linux XP2 RVA 0x23928f0
int TeamHasAncientRivalsVictory::GetNumWonders(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumWonders();
}

// Linux XP2 RVA 0x2393200
int TeamHasAncientRivalsVictory::GetScore(const GameCore::Player::Instance* p) {
    return p->GetScore();
}

// Linux XP2 RVA 0x2393290
int TeamHasAncientRivalsVictory::GetPlayerID(const GameCore::Player::Instance* p) {
    return static_cast<int>(p->GetID());
}

// Linux XP2 RVA 0x2392dc0
RequirementState TeamHasAncientRivalsVictory::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto* subject = GetSubject()->QueryInterface<ITeamInterface>();
        if (subject) {
            const auto team = subject->GetTeam();
            const auto* game = context->GetGame();
            if (game) {
                const auto& teams = game->GetPlayerManager().GetTeamPlayersMap();
                Victory::TeamScoreVec points;
                Victory::CalculatePoints(points, teams, GetNumRevealedHexes);
                Victory::CalculatePoints(points, teams, GetNumTilesPillaged);
                Victory::CalculatePoints(points, teams, GetNumCivicsCompleted);
                Victory::CalculatePoints(points, teams, GetNumWonders);
                Victory::FilterByHighestScore(points);
                if (Victory::ContainsTeam(points, team)) {
                    if (points.size() == 1) return RequirementState::Met;

                    Victory::TeamScoreVec scores;
                    Victory::CalculatePoints(scores, points, GetScore);
                    if (Victory::ContainsTeam(scores, team)) {
                        if (points.size() == 1) return RequirementState::Met;

                        auto winner = GameCore::TeamTypes::NO_TEAM;
                        auto lowest = GameCore::PlayerTypes::NO_PLAYER;
                        for (auto it = scores.begin(); it != scores.end(); ++it) {
                            const auto* members = std::get<0>(*it);
                            const auto id = Victory::FindLowestPlayerID(members);
                            if (winner == GameCore::TeamTypes::NO_TEAM || id < lowest) {
                                winner = GameCore::Context::Globals::GetPlayerManager().GetListTeamID(members);
                                lowest = id;
                            }
                        }
                        if (winner == team) return RequirementState::Met;
                    }
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23922c0
void TeamHasAncientRivalsVictory::PushTextArguments(LocalizedString& str) const {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* subject = GetSubject()->QueryInterface<ITeamInterface>();
    if (!subject) return;
    const auto* game = context->GetGame();
    if (!game) return;
    const auto* members = subject->GetTeamPlayers();
    const auto team = subject->GetTeam();
    const auto hexes = static_cast<int>(Victory::CalcTeamPointsSum(members, GetNumRevealedHexes));
    str.PushArgument(hexes);
    str.NameArgument(str.GetArgumentCount(), "HexesExplored");
    const auto pillaged = static_cast<int>(Victory::CalcTeamPointsSum(members, GetNumTilesPillaged));
    str.PushArgument(pillaged);
    str.NameArgument(str.GetArgumentCount(), "TilesPillaged");
    const auto civics = static_cast<int>(Victory::CalcTeamPointsSum(members, GetNumCivicsCompleted));
    str.PushArgument(civics);
    str.NameArgument(str.GetArgumentCount(), "CivicsCompleted");
    const auto wonders = static_cast<int>(Victory::CalcTeamPointsSum(members, GetNumWonders));
    str.PushArgument(wonders);
    str.NameArgument(str.GetArgumentCount(), "WondersPossessed");
    const auto& teams = game->GetPlayerManager().GetTeamPlayersMap();
    Victory::AddStatusIcon("ExploredStatusIcon", team, str, teams, GetNumRevealedHexes);
    Victory::AddStatusIcon("PillagedStatusIcon", team, str, teams, GetNumTilesPillaged);
    Victory::AddStatusIcon("CivicsStatusIcon", team, str, teams, GetNumCivicsCompleted);
    Victory::AddStatusIcon("WondersStatusIcon", team, str, teams, GetNumWonders);
    Victory::TeamScoreVec points;
    Victory::CalculatePoints(points, teams, GetNumRevealedHexes);
    Victory::CalculatePoints(points, teams, GetNumTilesPillaged);
    Victory::CalculatePoints(points, teams, GetNumCivicsCompleted);
    Victory::CalculatePoints(points, teams, GetNumWonders);
    int score = Victory::GetScoreForTeam(points, team);
    if (score < 0) score = 0;
    str.PushArgument(score);
    str.NameArgument(str.GetArgumentCount(), "VictoryPoints");
    Victory::FilterByHighestScore(points);
    const bool leading = Victory::ContainsTeam(points, team);
    auto state = SubRequirementState::InProgress;
    if (leading) state = points.size() == 1 ? SubRequirementState::Completed : SubRequirementState::Tied;
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "VictoryStatusIcon");
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasAncientRivalsVictory>> autoregTeamHasAncientRivalsVictory;
}
