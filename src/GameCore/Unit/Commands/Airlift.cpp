#include "GameCore/Map/Improvement/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Districts.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Commands/Airlift.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "au/GameCore/Unit/Commands/Airlift.cpp.h"
#include <cstring>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d290
void Airlift::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7d310
Airlift* Airlift::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp",
        38, 51, 0) Airlift();
}

// Linux XP2 RVA 0x2d7d370
Airlift::Airlift() {
    m_uiCommandTypeHash = Types::AIRLIFT;
}

// Linux XP2 RVA 0x2d7dea0
SharedParameters::InstanceRef Airlift::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp",
        333, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d7d350
GameCore::UnitCommandTypes Airlift::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
}

// Linux XP2 RVA 0x2d7de10
bool Airlift::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}



// Linux XP2 RVA 0x2d7e4c0
const Airlift::ClassParameters* Airlift::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d7d390
bool Airlift::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                       bool, ResultsType* pkResults) {
    Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (Definitions::GetUnitCommandDefinitions().Find(GetHash())) {
        if (!pkUnit->GetFormation()) return false;
        if (!pkUnit->CanMove()) return false;
        if (static_cast<int>(pkUnit->GetDomain()) == 1 || static_cast<int>(pkUnit->GetDomain()) == 0) return false;
        if (pkUnit->GetDefinition()->IsSpy()) return false;
        if (pkUnit->GetDefinition()->IsMakeTradeRoute()) return false;
        if (pkUnit->IsGreatPerson()) return false;

        const GameCore::PlotCoord origin(pkUnit->GetLocation());
        if (!origin.IsValid()) return false;

        const auto& buildings = Definitions::GetBuildingDefinitions();
        GameCore::BuildingTypes requiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
        for (auto buildingIt = buildings.begin(); buildingIt != buildings.end(); ++buildingIt) {
            const auto* technology = (*buildingIt)->GetPrereqTechReference();
            if (technology && std::strcmp(technology->GetTypeName(), "TECH_ADVANCED_FLIGHT") == 0) {
                requiredBuilding = static_cast<GameCore::BuildingTypes>((*buildingIt)->GetCollectionIndex());
                break;
            }
        }

        if (IsValidAirliftLocation(pkUnit, origin, requiredBuilding)) {
            GameCore::PlotCoord target;
            if (kRequest.pkParameters) {
                target = GetParameters(kRequest.pkParameters)->AsLocation();
            }
            if (!target.IsValid()) {
                const auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
                const auto* map = Context::Globals::GetMap();
                map->GetUnits();
                const auto locationLayer = pkUnit->GetLocationLayer();
                eastl::vector<unsigned int> targetPlots;
                targetPlots.reserve(32);

                const auto& districts = player.GetDistricts().GetList();
                for (auto district = districts.Begin(); district != districts.End(); district++) {
                    if (district->IsComplete() && district->GetAirSlots() > 0 && !district->IsCityCenter() &&
                        map->GetPlotDistance(district->GetLocation(), pkUnit->GetLocation()) >= 2 &&
                        district->GetCity()->GetBuildings().HasBuilding(requiredBuilding) &&
                        !district->GetCity()->GetBuildings().IsPillaged(requiredBuilding)) {
                        const auto& districtLocation = district->GetLocation();
                        // Linux XP2 RVA 0x2d7e000
                        const auto iterateLocalPlotsFcn =
                            [pkUnit, &targetPlots, locationLayer](const GameCore::Map::Plot::Instance* plot) {
                                if (GameCore::Unit::Placement::IsValidLocation(
                                        pkUnit, plot->GetLocation(), 5, nullptr, 0x7fffffff, {}) != 1) return;
                                const auto& unitContainer = Context::Globals::GetMap()->GetUnits();
                                const auto& units = unitContainer.GetUnits(plot->GetLocation(), locationLayer);
                                const auto count = GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                                    pkUnit->GetFormation(), units, false);
                                if (count >= Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return;
                                targetPlots.push_back(plot->GetIndex());
                            };
                        map->IterateNeighbors(districtLocation, 1, iterateLocalPlotsFcn);
                    }
                }

                for (const int& improvementPlot : player.GetImprovements().GetImprovementPlots()) {
                    const auto* plot = map->GetPlot(improvementPlot);
                    if (plot && plot->GetImprovement().IsValid() && !plot->GetImprovement().IsPillaged()) {
                        const auto* airSlots = plot->GetImprovement().GetProperties().FindVariant(0x65eb5c0du);
                        if (airSlots && static_cast<int>(*airSlots) > 0) {
                            const auto& districtLocation = plot->GetLocation();
                            // Linux XP2 RVA 0x2d7e1d0
                            const auto iterateLocalPlotsFcn =
                                [pkUnit, &targetPlots, locationLayer](const GameCore::Map::Plot::Instance* neighbor) {
                                    if (GameCore::Unit::Placement::IsValidLocation(
                                            pkUnit, neighbor->GetLocation(), 5, nullptr, 0x7fffffff, {}) != 1) return;
                                    const auto& unitContainer = Context::Globals::GetMap()->GetUnits();
                                    const auto& units = unitContainer.GetUnits(neighbor->GetLocation(), locationLayer);
                                    const auto count = GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                                        pkUnit->GetFormation(), units, false);
                                    if (count >= Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return;
                                    targetPlots.push_back(neighbor->GetIndex());
                                };
                            map->IterateNeighbors(districtLocation, 1, iterateLocalPlotsFcn);
                        }
                    }
                }

                if (targetPlots.size() == 0) return false;
                if (pkResults) {
                    pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
                }
                return true;
            }

            if (IsValidAirliftLocation(pkUnit, target, requiredBuilding)) {
                const auto* map = Context::Globals::GetMap();
                const auto& unitContainer = map->GetUnits();
                const auto& units = unitContainer.GetUnits(target, pkUnit->GetLocationLayer());
                for (GameCore::Map::ComponentIDFixedVector::const_iterator unitID = units.begin();
                     unitID != units.end(); ++unitID) {
                    if (unitID->IsValid()) {
                        const auto& owner = Context::Globals::GetPlayer(unitID->GetOwner());
                        auto* unit = owner.GetUnits().Find(unitID->GetID());
                        if (unit) {
                            if (unit->GetOwner() != pkUnit->GetOwner()) return false;
                            if (unit->GetFormationClass() == pkUnit->GetFormationClass()) return false;
                        }
                    }
                }
                return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d7dac0
bool Airlift::IsValidAirliftLocation(const GameCore::Unit::Instance* pkUnit,
                                     const GameCore::PlotCoord kLocation,
                                     GameCore::BuildingTypes eRequiredBuilding) {
    const auto* map = Context::Globals::GetMap();
    bool found = false;
    // Linux XP2 RVA 0x2d7e3a0
    const auto visit = [pkUnit, &found, &eRequiredBuilding](const GameCore::Map::Plot::Instance* plot) {
        const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && district->GetOwner() == pkUnit->GetOwner() &&
            district->GetAirSlots() > 0 &&
            district->GetCity()->GetBuildings().HasBuilding(eRequiredBuilding) &&
            !district->GetCity()->GetBuildings().IsPillaged(eRequiredBuilding)) {
            found = true;
        }

        if (plot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) return;
        if (plot->GetImprovementOwner() != pkUnit->GetOwner()) return;
        if (plot->GetImprovement().IsPillaged()) return;
        const auto* airSlots = plot->GetImprovement().GetProperties().FindVariant(0x65eb5c0du);
        if (airSlots && static_cast<int>(*airSlots) > 0) found = true;
    };
    map->IterateNeighbors(kLocation, 1, visit);
    return found;
}

// Linux XP2 RVA 0x2d7dbc0
void Airlift::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord target = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!target.IsValid()) return;
    if (GameCore::Unit::Placement::IsValidLocation(
            pkUnit, target, 5, nullptr, 0x7fffffff, {}) != 1) return;

    const auto* map = Context::Globals::GetMap();
    const auto& units = map->GetUnits().GetUnits(target, pkUnit->GetLocationLayer());
    const auto* formation = pkUnit->GetFormation();
    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) >= Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return;

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()),
                          pkUnit->GetComponentID(), 0);
    Reporting::Event::Send(0xa84839a6u, pkUnit->GetComponentID(),
                          pkUnit->GetLocation(), target.x, target.y);
    Context::Globals::GetGame()->GetSignals().OnUnitAirLifted.Dispatch(pkUnit, target);
    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), target, 1, 0);
    GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
    pkUnit->EditFormation()->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
