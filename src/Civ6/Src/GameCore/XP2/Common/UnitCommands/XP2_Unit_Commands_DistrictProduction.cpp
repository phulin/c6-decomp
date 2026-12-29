#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/Unit/Commands/XP2/DistrictProduction.cpp.h"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93100
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93210
bool DistrictProduction::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const GameCore::Unit::Commands::Command&,
                                  bool,
                                  GameCore::Unit::Commands::ResultsType*) {
    if (pkUnit == nullptr || pkUnit->GetBuildCharges() <= 0 || pkUnit->IsGreatPerson() ||
        !pkUnit->CanMove()) return false;

    const auto* plot = pkUnit->GetPlot();
    if (plot == nullptr) return false;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) && plot->GetOwner() != pkUnit->GetOwner())
        return false;

    if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1) ||
        plot->GetCityAttributes().IsDistrictComplete()) return false;
    if (GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(
            plot->GetCityAttributes().GetDistrictType()))->IsInternalOnly()) return false;

    const auto* city = GameCore::City::CManager::EditCity(
        plot->GetCityAttributes().GetOwningCity());
    const auto& queue = city->GetBuildQueue();
    if (queue.GetCurrentProductionDistrict() == static_cast<GameCore::DistrictTypes>(-1) || queue.GetCurrentProductionDistrict() != plot->GetCityAttributes().GetDistrictType()) return false;

    int percent = 0;
    return CanAddProduction(pkUnit, plot->GetCityAttributes().GetDistrictType(), percent);
}

// Linux XP2 RVA 0x2d93390
bool DistrictProduction::CanAddProduction(const GameCore::Unit::Instance* pkUnit,
                                          GameCore::DistrictTypes eDistrict,
                                          int& iPercentAdded) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetUnitModifiedDistrictPercent() > 0) {
        iPercentAdded = player.GetUnitModifiedDistrictPercent();
        return true;
    }

    const auto& productions = GameCore::Definitions::GetDistrict_BuildChargeProductionDefinitions();
    for (auto* production : productions) {
        const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
        const auto* district = districts.Find(production->GetDistrictType());
        if (district) {
            const auto districtType = static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex());
            if (districtType == eDistrict) {
                const auto& units = GameCore::Definitions::GetUnitDefinitions();
                const auto* unit = units.Find(production->GetUnitType());
                if (unit) {
                    const auto unitType = static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
                    if (unitType == pkUnit->GetType()) {
                        iPercentAdded = production->GetPercentProductionPerCharge();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d934a0
void DistrictProduction::Start(GameCore::Unit::Instance* pkUnit,
                               const GameCore::Unit::Commands::Command& kCommand) {
    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* plot = pkUnit->GetPlot();
    const auto district = plot->GetCityAttributes().GetDistrictType();
    auto& city = *GameCore::City::CManager::EditCity(
        plot->GetCityAttributes().GetOwningCity());
    auto& queue = city.EditBuildQueue();
    int percentAdded = 0;
    if (!CanAddProduction(pkUnit, plot->GetCityAttributes().GetDistrictType(), percentAdded)) return;

    const GameCore::FixedPoint percent(percentAdded);
    const GameCore::FixedPoint cost(queue.GetDistrictProductionCost(
        district, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1)));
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

} // namespace GameCore::Unit::Commands::XP2
