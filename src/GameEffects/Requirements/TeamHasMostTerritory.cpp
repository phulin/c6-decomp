#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/InstancePlayers.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/ManagerTeams.inl"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/TeamHasMostTerritory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2394bb0
void TeamHasMostTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395240
void TeamHasMostTerritory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2394e00
// Linux XP2 RVA 0x2394e60
TeamHasMostTerritory::~TeamHasMostTerritory() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2394ba0
const char* TeamHasMostTerritory::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY";
}

// Linux XP2 RVA 0x2394d50
bool TeamHasMostTerritory::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409350
        [this](const int&) {
            OnGameTurnStarted();
        });
    return true;
}

// Linux XP2 RVA 0x2394d40
int TeamHasMostTerritory::GetTerritorySize(const GameCore::Player::Instance* p) {
    return p->GetStats().GetNumOwnedTiles();
}

// Linux XP2 RVA 0x2394e80
RequirementState TeamHasMostTerritory::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    const auto* subject = GetSubject()->QueryInterface<ITeamInterface>();
    if (context && subject) {
        const auto team = subject->GetTeam();
        const auto* game = context->GetGame();
        if (game) {
            Victory::TeamScoreVec points;
            Victory::CalculatePoints(points, game->GetPlayerManager().GetTeamPlayersMap(), GetTerritorySize);
            if (Victory::ContainsTeam(points, team)) {
                if (points.size() == 1) return RequirementState::Met;
                if (Victory::ScoreTieBreaker(points, team)) return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}


// Linux XP2 RVA 0x2394bc0
void TeamHasMostTerritory::PushTextArguments(LocalizedString& str) const {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    const auto* subject = GetSubject()->QueryInterface<ITeamInterface>();
    if (!context || !subject) return;
    const auto team = subject->GetTeam();
    const auto* game = context->GetGame();
    if (!game) return;
    const auto territorySize = static_cast<int>(Victory::CalcTeamPointsSum(subject->GetTeamPlayers(), GetTerritorySize));
    str.PushArgument(territorySize);
    str.NameArgument(str.GetArgumentCount(), "TerritorySize");
    game->GetPlayerManager().GetAliveMajors();
    Victory::TeamScoreVec scores;
    Victory::AddStatusIcon("TerritorySizeIcon", team, str, game->GetPlayerManager().GetTeamPlayersMap(), GetTerritorySize);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostTerritory>> autoregTeamHasMostTerritory;
}
