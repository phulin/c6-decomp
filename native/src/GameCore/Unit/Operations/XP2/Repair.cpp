#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7b60
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7b90
Repair * Repair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.cpp",
        36, 51, 0) Repair();
}

// Linux XP2 RVA 0x2dc7c00
UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7c30
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc7c60
bool Repair::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetBuildCharges() <= 0 || !pkUnit->CanMove()) return false;

    const auto improvementType = pkPlot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes{-1} || !pkPlot->IsImprovementPillaged() ||
        GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;

    const auto * improvement = GameCore::Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned>(improvementType));
    if (improvement) {
        const auto & validBuildUnits = improvement->GetValidBuildUnits();
        const auto * mode = GameCore::Definitions::GetImprovement_MODEDefinitions().Find(
            static_cast<unsigned>(improvementType));
        if (mode && (mode->IsIndustry() || mode->IsCorporation())) goto checkOwner;

        auto unit = validBuildUnits.begin();
        const auto end = validBuildUnits.end();
        if (unit != end) {
            ++unit;
            do {
                const auto * validBuildUnit = *(unit - 1);
                if (!validBuildUnit->IsValidRepairOnly()) goto checkOwner;
                if (validBuildUnit->GetUnitReference()->GetUnitTypeHash() ==
                    pkUnit->GetDefinition()->GetTypeHash()) goto checkOwner;
            } while (unit++ != end);
        }
        if (validBuildUnits.GetCount() != 0) return false;
    }

checkOwner:
    const auto owner = pkPlot->GetOwner();
    if (owner != GameCore::PlayerTypes{-1} && owner != pkUnit->GetOwner()) {
        if (GameCore::Context::Globals::GetPlayer(owner).GetInfluence().GetSuzerain() !=
            pkUnit->GetOwner()) return false;
    }
    if (bIsExclusionTest) return true;

    auto & climate = GameCore::Game::Climate::Manager::Get();
    const auto event = climate.GetDroughtModel().GetActiveDroughtTypeAtPlot(pkPlot->GetIndex());
    if (event == GameCore::RandomEventTypes{-1}) return true;
    if (climate.GetDroughtModel().IsDroughtRelatedImprovement(event, improvementType)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATION_REPAIR_BLOCKED_BY_DROUGHT");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations::XP2
