#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Reconstruction/inc/GameEffects/Requirements/Victory/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostTerritory>> autoregTeamHasMostTerritory;
}
