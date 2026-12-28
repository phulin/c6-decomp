#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Unit/Commands/Paradrop.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Paradrop.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8cff0
void Paradrop::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8d070
Paradrop* Paradrop::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.cpp",
        41, 51, 0) Paradrop();
}

// Linux XP2 RVA 0x2d8d0d0
Paradrop::Paradrop() {
    m_uiCommandTypeHash = Types::PARADROP;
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.cpp",
        326, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8d0b0
GameCore::UnitCommandTypes Paradrop::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::PARADROP);
}

// Linux XP2 RVA 0x2d8d960
bool Paradrop::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d8de60
Paradrop::ClassParameters* Paradrop::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d8de30
const Paradrop::ClassParameters* Paradrop::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
