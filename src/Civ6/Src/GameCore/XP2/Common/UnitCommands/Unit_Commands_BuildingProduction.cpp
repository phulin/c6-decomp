#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_BuildingProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/BuildingProduction.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7e950
void BuildingProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7ea50
bool BuildingProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const Command&,
                                  bool,
                                  ResultsType*) {
    if (pkUnit != nullptr) {
        if (pkUnit->GetBuildCharges() <= 0) return false;
        if (pkUnit->IsGreatPerson() ||
            !pkUnit->CanMove()) return false;

        const auto* plot = pkUnit->GetPlot();
        if (plot == nullptr) return false;
        if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner())
            return false;

        if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) ||
            !plot->GetCityAttributes().IsDistrictComplete()) {
            if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
                    plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

            const auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
            const auto& queue = city->GetBuildQueue();
            if (queue.GetCurrentProductionBuilding() == static_cast<GameCore::BuildingTypes>(-1)) return false;
            if (queue.GetConstructionPlot(queue.GetCurrentProductionBuilding()) != pkUnit->GetPlot()->GetIndex())
                return false;

            int percent = 0;
            return CanAddProduction(pkUnit, queue.GetCurrentProductionBuilding(), percent);
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d7ebd0
bool BuildingProduction::CanAddProduction(const GameCore::Unit::Instance* pkUnit,
                                          GameCore::BuildingTypes eBuilding,
                                          int& iPercentAdded) {
    auto production = GameCore::Definitions::GetBuilding_BuildChargeProductionDefinitions().begin();
    for (; production != GameCore::Definitions::GetBuilding_BuildChargeProductionDefinitions().end(); ++production) {
        const auto* chargeProduction = *production;
        const auto* building = GameCore::Definitions::GetBuildingDefinitions().Find(
            chargeProduction->GetBuildingType());
        if (building == nullptr || building->GetCollectionIndex() != static_cast<uint32>(eBuilding)) continue;

        const auto* unit = GameCore::Definitions::GetUnitDefinitions().Find(
            chargeProduction->GetUnitType());
        if (unit == nullptr || unit->GetCollectionIndex() != static_cast<uint32>(pkUnit->GetType())) continue;

        iPercentAdded = chargeProduction->GetPercentProductionPerCharge();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d7ecb0
void BuildingProduction::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    auto* city = GameCore::City::CManager::EditCity(plot->GetCityAttributes().GetOwningCity());
    auto& queue = city->EditBuildQueue();
    int percentAdded = 0;
    if (!CanAddProduction(pkUnit, queue.GetCurrentProductionBuilding(), percentAdded)) return;

    const GameCore::FixedPoint percent(percentAdded);
    const GameCore::FixedPoint cost(queue.GetBuildingProductionCost(
        queue.GetCurrentProductionBuilding(), static_cast<GameCore::FeatureTypes>(-1),
        static_cast<GameCore::ResourceTypes>(-1)));
    queue.AddProgress(cost * percent / GameCore::FixedPoint(100), GameCore::FixedPoint(0), true);

    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }
    if (GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
        GameCore::Reporting::Event::Send(
            0xe23b112du, pkUnit->GetComponentID(),
            static_cast<int>(0xb164c04cu));
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0) {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
