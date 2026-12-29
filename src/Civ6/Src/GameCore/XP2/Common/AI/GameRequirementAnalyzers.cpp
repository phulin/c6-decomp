#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/OpponentIsBarbarianRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa40
GameRequirementAnalysis::DataPtr OpponentIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa50
bool OpponentIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER) return GameCore::Context::Globals::GetPlayer(analysis.Opponent).IsBarbarian();
    return true;
}

} // namespace GameCore::AI

#include "au/GameCore/AI/OpponentIsDistrictRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa70
GameRequirementAnalysis::DataPtr OpponentIsDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa80
bool OpponentIsDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.DistrictInstance != nullptr;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/AI/OpponentIsFortifiedRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa90
GameRequirementAnalysis::DataPtr OpponentIsFortifiedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efaa0
bool OpponentIsFortifiedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Unit && analysis.Unit->GetFortifyTurns() > 0;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/GameCore/AI/PlayerAtPeaceRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0000
GameRequirementAnalysis::DataPtr PlayerAtPeaceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0010
bool PlayerAtPeaceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return !analysis.Player->GetDiplomacy().IsAtWarWith(analysis.Opponent);
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlayerAttackingRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20effe0
GameRequirementAnalysis::DataPtr PlayerAttackingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efff0
bool PlayerAttackingRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/PlayerGaveMostInfluenceRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f08b0
GameRequirementAnalysis::DataPtr PlayerGaveMostInfluenceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f08c0
bool PlayerGaveMostInfluenceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == GameCore::PlayerTypes::NO_PLAYER || !analysis.Player) return false;
    const GameCore::Player::Instance& opponent =
        GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
    return opponent.GetInfluence().GetMostTokensReceived() <
        opponent.GetInfluence().GetTokensReceived(analysis.Player->GetID()) + analysis.Count;
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlayerHasPantheonRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09b0
GameRequirementAnalysis::DataPtr PlayerHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f09c0
bool PlayerHasPantheonRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Player) return analysis.Player->GetID() == analysis.Opponent;
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "au/GameCore/AI/PlayerInGoldenAgeRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0940
GameRequirementAnalysis::DataPtr PlayerInGoldenAgeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0950
bool PlayerInGoldenAgeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player) return false;
    const GameCore::Game::Eras& gameEras = GameCore::Game::Eras::Get();
    return gameEras.HasGoldenAge(analysis.Player->GetID()) ||
        gameEras.HasHeroicGoldenAge(analysis.Player->GetID());
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlayerIsBarbarianRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0040
GameRequirementAnalysis::DataPtr PlayerIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0050
bool PlayerIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlayerIsMinorCivRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0070
GameRequirementAnalysis::DataPtr PlayerIsMinorCivRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0080
bool PlayerIsMinorCivRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && !analysis.Player->IsMajor() && !analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/AI/PlayerIsReligionFounderRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f00b0
GameRequirementAnalysis::DataPtr PlayerIsReligionFounderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f00c0
bool PlayerIsReligionFounderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Religion == GameCore::ReligionTypes::NO_RELIGION) return true;
    if (!analysis.Player) return false;
    return analysis.Player->GetReligion().IsReligionCreatedBy(
        analysis.Religion, analysis.Player->GetID());
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotAdjacentToCoastRequirement.cpp.h"

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20eda20
GameRequirementAnalysis::DataPtr PlotAdjacentToCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eda30
bool PlotAdjacentToCoastRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborCoast = false;
        // Linux XP2 RVA 0x20f2740
        const auto checkForDistrictFcn =
            [&hasNeighborCoast](const Map::Plot::Instance* plot) {
                if (plot->IsShallowWater()) hasNeighborCoast = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborCoast) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlotAdjacentToLakeRequirement.cpp.h"

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20edae0
GameRequirementAnalysis::DataPtr PlotAdjacentToLakeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20edaf0
bool PlotAdjacentToLakeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborLake = false;
        // Linux XP2 RVA 0x20f2830
        const auto checkForDistrictFcn =
            [&hasNeighborLake](const Map::Plot::Instance* plot) {
                if (plot->IsLake()) hasNeighborLake = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborLake) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "au/GameCore/AI/PlotAdjacentToOwnerRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee0b0
GameRequirementAnalysis::DataPtr PlotAdjacentToOwnerRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee0c0
bool PlotAdjacentToOwnerRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Player && analysis.Unit) {
        if (analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1)) {
            const auto& units = analysis.Player->GetUnits();
            for (const auto& unit : units) {
                if (unit.GetType() == analysis.Unit1 && unit.GetAiController() == -1) {
                    return false;
                }
            }
        }

        if (analysis.Unit->GetAiController() != -1) {
            const auto* controllingTree = analysis.Player->GetBehaviorTreeManager().FindById(
                analysis.Unit->GetAiController());
            if (controllingTree && controllingTree->GetOperation()) return true;
        }
    }
    return analysis.Player != nullptr;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/AI/PlotAdjacentToRiverRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee5f0
GameRequirementAnalysis::DataPtr PlotAdjacentToRiverRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee600
bool PlotAdjacentToRiverRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) return analysis.Plot->IsRiver();

    if (analysis.DistrictInstance) {
        const auto* pkPlot = analysis.DistrictInstance->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    } else if (analysis.City) {
        const auto* pkPlot = analysis.City->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    }
    return false;
}

} // namespace GameCore::AI
