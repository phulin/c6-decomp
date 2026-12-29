#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/Repair.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7b60
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7c60
bool Repair::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0 || !pkUnit->CanMove()) return false;

    const auto improvementType = pkPlot->GetImprovementType();
    if (improvementType == static_cast<GameCore::ImprovementTypes>(-1) || !pkPlot->IsImprovementPillaged() ||
        GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;

    const auto * improvement = GameCore::Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned>(improvementType));
    if (improvement) {
        const auto & validBuildUnits = improvement->GetValidBuildUnits();
        const auto * mode = GameCore::Definitions::GetImprovement_MODEDefinitions().Find(
            static_cast<unsigned>(improvementType));
        bool correctUnit = false;
        if (mode && (mode->IsIndustry() || mode->IsCorporation())) {
            correctUnit = true;
        } else {
            for (const auto & validUnit : validBuildUnits) {
                if (validUnit->IsValidRepairOnly()) {
                    if (validUnit->GetUnitReference()->GetUnitTypeHash() ==
                        pkUnit->GetDefinition()->GetTypeHash()) {
                        correctUnit = true;
                        break;
                    }
                } else {
                    correctUnit = true;
                    break;
                }
            }
        }
        if (!correctUnit && validBuildUnits.GetCount() != 0) return false;
    }

    const auto owner = pkPlot->GetOwner();
    if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
        bool friendlyTerritory = false;
        if (owner == pkUnit->GetOwner()) {
            friendlyTerritory = true;
        } else {
            const auto & plotOwner = GameCore::Context::Globals::GetPlayer(owner);
            friendlyTerritory = plotOwner.GetInfluence().GetSuzerain() == pkUnit->GetOwner();
        }
        if (!friendlyTerritory) return false;
    }
    if (bIsExclusionTest) return true;

    auto & climate = GameCore::Game::Climate::Manager::Get();
    const auto event = climate.GetDroughtModel().GetActiveDroughtTypeAtPlot(pkPlot->GetIndex());
    if (event != static_cast<GameCore::RandomEventTypes>(-1) &&
        climate.GetDroughtModel().IsDroughtRelatedImprovement(event, improvementType)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_REPAIR_BLOCKED_BY_DROUGHT");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }
    return true;
}

} // namespace GameCore::Unit::Operations::XP2
