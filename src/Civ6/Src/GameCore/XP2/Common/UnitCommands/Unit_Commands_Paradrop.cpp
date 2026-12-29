#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8cff0
void Paradrop::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8d0f0
bool Paradrop::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                        bool bIsExclusionTest, ResultsType* pkResults) {
    Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!Definitions::GetUnitCommandDefinitions().Find(GetHash())) return false;

    if (!pkUnit->GetMovementModifiers().CanParadrop() || !pkUnit->GetFormation()) return false;
    if (static_cast<int>(pkUnit->GetDomain()) == 1 || static_cast<int>(pkUnit->GetDomain()) == 0) return false;
    if (pkUnit->GetDefinition()->IsSpy()) return false;
    if (pkUnit->GetDefinition()->IsMakeTradeRoute()) return false;
    if (pkUnit->IsGreatPerson()) return false;
    const bool canMove = pkUnit->CanMove();
    if (!canMove) return false;
    if (bIsExclusionTest) return canMove;

    const PlotCoord origin(pkUnit->GetLocation());
    if (!origin.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (pkUnit->HasMoved()) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_PARADROP_FAILURE_REQUIRES_FULL_MOVEMENT");
            Reporting::AddString(*pkResults, 0x87150719u, error);
        }
        return false;
    }

    map->GetPlot(origin)->GetOwner();
    const auto territory = Rules::Movement::Get().GetDiplomaticTerritory(
        pkUnit->GetOwner(), map->GetPlot(origin));
    if (static_cast<int>(territory) != 1 && !IsDepartingFromAirfield(pkUnit, origin)) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_PARADROP_FAILURE_FRIENDLY_TERRITORY");
            Reporting::AddString(*pkResults, 0x87150719u, error);
        }
        return false;
    }

    if (Formation::Movement::IsInZOC(pkUnit->GetFormation())) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_PARADROP_FAILURE_IN_ZOC");
            Reporting::AddString(*pkResults, 0x87150719u, error);
        }
        return false;
    }

    PlotCoord target;
    if (kRequest.pkParameters) {
        target = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    const auto* parameters = Context::Globals::GetParameters();
    int range = parameters->PARADROP_SHORT_RANGE();
    if (IsDepartingFromAirfield(pkUnit, origin)) {
        range = Context::Globals::GetParameters()->PARADROP_LONG_RANGE();
    }

    const auto& visibility = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetVisibility();
    map->GetUnits();
    pkUnit->GetLocationLayer();
    if (target.IsValid()) {
        if (!visibility.IsVisible(target)) return false;
        if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
                pkUnit, target, 5, nullptr, 0x7fffffff, {})) != 1) {
            return false;
        }
        const auto* plot = map->GetPlot(target);
        if (plot->IsWater()) return false;
        if (map->GetPlotDistance(pkUnit->GetLocation(), target) > range) return false;
        return Rules::Movement::Get().CanDropOnLocation(pkUnit, target);
    }

    eastl::vector<unsigned int> targetPlots;
    targetPlots.reserve(32);
    // Linux XP2 RVA 0x2d8db50
    const auto visit = [pkUnit, &visibility, &targetPlots](const GameCore::Map::Plot::Instance* plot) {
        if (!visibility.IsVisible(plot->GetLocation())) return;
        if (plot->IsWater()) return;
        if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
                pkUnit, plot->GetLocation(), 5, nullptr, 0x7fffffff, {})) != 1) {
            return;
        }
        if (!Rules::Movement::Get().CanDropOnLocation(pkUnit, plot->GetLocation())) return;
        targetPlots.push_back(plot->GetIndex());
    };
    map->IterateNeighbors(origin, static_cast<uint>(range), visit);

    if (targetPlots.size() != 0) {
        if (pkResults) {
            pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d8d6d0
void Paradrop::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const PlotCoord target = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!target.IsValid()) return;
    if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
            pkUnit, target, 5, nullptr, 0x7fffffff, {})) != 1) {
        return;
    }
    if (!Rules::Movement::Get().CanDropOnLocation(pkUnit, target)) return;

    auto* formation = pkUnit->EditFormation();
    if (formation->GetUnitCount() > 1) {
        formation->RemoveUnit(pkUnit->GetID());
        Context::Globals::GetPlayer(pkUnit->GetOwner()).EditFormations().Create(pkUnit->GetID());
    }

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()),
                          pkUnit->GetComponentID(), 0);
    Reporting::Event::Send(0x2e056017u, pkUnit->GetComponentID(),
                          pkUnit->GetLocation(), target.x, target.y);
    Context::Globals::GetGame()->GetSignals().OnUnitParadropped.Dispatch(pkUnit, target);
    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), target, 1, 0);
    GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
    pkUnit->EditFormation()->FinishMoves();
    Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8d620
bool Paradrop::IsDepartingFromAirfield(const GameCore::Unit::Instance* pkUnit,
                                       const GameCore::PlotCoord kLocation) {
    const auto* map = Context::Globals::GetMap();
    bool found = false;
    // Linux XP2 RVA 0x2d8dd20
    const auto visit = [pkUnit, &found](const GameCore::Map::Plot::Instance* plot) {
        const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && district->GetOwner() == pkUnit->GetOwner() &&
            district->GetAirSlots() > 0 && !district->IsCityCenter()) {
            found = true;
        }
        if (found) return;
        if (plot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) return;
        const auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (plot->GetImprovementOwner() != pkUnit->GetOwner()) return;
        if (plot->IsImprovementPillaged()) return;
        if (player.GetImprovements().IsOccupiedByEnemy(static_cast<int>(plot->GetImprovementType()))) return;
        if (Definitions::GetImprovementDefinitions().At(
                static_cast<unsigned int>(plot->GetImprovementType()))->GetAirSlots() > 0) {
            found = true;
        }
    };
    map->IterateNeighbors(kLocation, 1, visit);
    return found;
}

// Linux XP2 RVA 0x2d8d9f0
SharedParameters::InstanceRef Paradrop::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("Unit_Commands_Paradrop.cpp"),
        326, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8d960
bool Paradrop::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d8d070
Paradrop* Paradrop::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("Unit_Commands_Paradrop.cpp"),
        41, 51, 0) Paradrop();
}

// Linux XP2 RVA 0x2d8d0b0
GameCore::UnitCommandTypes Paradrop::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::PARADROP);
}

// Linux XP2 RVA 0x2d8d0d0
Paradrop::Paradrop() {
    m_uiCommandTypeHash = Types::PARADROP;
}

} // namespace GameCore::Unit::Commands
