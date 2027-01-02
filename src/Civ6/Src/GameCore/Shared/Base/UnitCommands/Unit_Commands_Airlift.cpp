#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitCommands\Unit_Commands_Airlift.cpp)", "Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp");

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include <cstring>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d290
void Airlift::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7d310
Airlift* Airlift::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        38, 51, 0) Airlift();
}

// Linux XP2 RVA 0x2d7d350
GameCore::UnitCommandTypes Airlift::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
}

// Linux XP2 RVA 0x2d7d370
Airlift::Airlift() {
    m_uiCommandTypeHash = Types::AIRLIFT;
}

// Linux XP2 RVA 0x2d7d390
bool Airlift::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                       bool, ResultsType* pkResults) {
    const auto& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* const pUnitCommandInfo = Definitions::GetUnitCommandDefinitions().Find(GetHash());
    if (pUnitCommandInfo) {
        if (!pkUnit->GetFormation()) return false;
        if (!pkUnit->CanMove()) return false;
        if (static_cast<int>(pkUnit->GetDomain()) == 1 || static_cast<int>(pkUnit->GetDomain()) == 0) return false;
        if (pkUnit->GetDefinition()->IsSpy()) return false;
        if (pkUnit->GetDefinition()->IsMakeTradeRoute()) return false;
        if (pkUnit->IsGreatPerson()) return false;

        const GameCore::PlotCoord origin(pkUnit->GetLocation());
        GameCore::BuildingTypes requiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
        if (origin.IsValid()) {
            const auto& buildings = Definitions::GetBuildingDefinitions();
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
                            map->GetPlotDistance(district->GetLocation(), pkUnit->GetLocation()) > 1 &&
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
                            if (airSlots) {
                            const int iAirlift = *airSlots;
                            if (iAirlift > 0) {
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
                    }

                    if (targetPlots.size() > 0) {
                        if (pkResults) {
                            pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
                        }
                        return true;
                    }
                    return false;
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
    }
    return false;
}

// Linux XP2 RVA 0x2d7dbc0
void Airlift::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (pkUnit) {
        const PlotCoord & kLocation = GetParameters(kCommand.pkParameters)->AsLocation();
        if (kLocation.IsValid()) {
            if (GameCore::Unit::Placement::IsValidLocation(pkUnit, kLocation, 5, nullptr, 0x7fffffff, {}) == 1) {
                const auto & kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(kLocation, pkUnit->GetLocationLayer());
                if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), kPlotUnits, false) < Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()), pkUnit->GetComponentID(), 0);
                    Reporting::Event::Send(0xa84839a6u, pkUnit->GetComponentID(), pkUnit->GetLocation(), kLocation.x, kLocation.y);

                    Game::Instance * game = Context::Globals::GetGame();
                    Game::Signals & gameSignals = game->GetSignals();
                    gameSignals.OnUnitAirLifted.Dispatch(pkUnit, kLocation);

                    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), kLocation, 1, 0);
                    GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
                    pkUnit->EditFormation()->FinishMoves();

                    BaseHandler::Start(pkUnit, kCommand);
                }
            }
        }
    }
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

// Linux XP2 RVA 0x2d7de10
bool Airlift::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d7dea0
SharedParameters::InstanceRef Airlift::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        333, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
