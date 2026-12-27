#include "GameCore/Unit/Commands/Jump.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Jump.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8a910
void Jump::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8a990
Jump* Jump::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.cpp",
        37, 51, 0) Jump();
}

// Linux XP2 RVA 0x2d8a9f0
Jump::Jump() {
    m_uiCommandTypeHash = Types::MOVE_JUMP;
}

// Linux XP2 RVA 0x2d8aa10
bool Jump::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                    bool bIsExclusionTest, ResultsType* pkResults) {
    Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!Definitions::GetUnitCommandDefinitions().Find(GetHash())) return false;

    if (pkUnit->GetMovementModifiers().GetJumpRange() <= 0 || !pkUnit->GetFormation()) {
        return false;
    }
    if (!pkUnit->CanMove()) return false;
    if (bIsExclusionTest) return true;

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

    const int range = pkUnit->GetMovementModifiers().GetJumpRange();
    const auto& visibility = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetVisibility();
    map->GetUnits();
    pkUnit->GetLocationLayer();
    if (target.IsValid()) {
        if (!visibility.IsVisible(target)) return false;

        if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
                pkUnit, target, 4, nullptr, 0x7fffffff, {})) != 1) {
            return false;
        }
        map->GetPlot(target);
        if (map->GetPlotDistance(pkUnit->GetLocation(), target) > range) return false;
        return Rules::Movement::Get().CanDropOnLocation(pkUnit, target);
    }

    eastl::vector<unsigned int> targetPlots;
    targetPlots.reserve(32);
    // Linux XP2 RVA 0x2d8b280
    const auto visit = [pkUnit, &visibility, &targetPlots](
                           const GameCore::Map::Plot::Instance* plot) {
        if (!visibility.IsVisible(plot->GetLocation())) return;

        if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
                pkUnit, plot->GetLocation(), 4, nullptr, 0x7fffffff, {})) != 1) {
            return;
        }
        if (!Rules::Movement::Get().CanDropOnLocation(pkUnit, plot->GetLocation())) return;
        targetPlots.push_back(plot->GetIndex());
    };
    map->IterateNeighbors(origin, static_cast<uint>(range), visit);

    if (targetPlots.size() == 0) return false;
    if (pkResults) {
        pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
    }
    return true;
}

// Linux XP2 RVA 0x2d8ae40
void Jump::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const PlotCoord target = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!target.IsValid()) return;

    if (static_cast<int>(GameCore::Unit::Placement::IsValidLocation(
            pkUnit, target, 5, nullptr, 0x7fffffff, {})) != 1) {
        return;
    }
    if (!Rules::Movement::Get().CanDropOnLocation(pkUnit, target)) return;

    auto* formation = pkUnit->EditFormation();
    if (formation->GetUnitCount() >= 2) {
        formation->RemoveUnit(pkUnit->GetID());
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditFormations().Create(pkUnit->GetID());
    }

    Reporting::Event::Send(Reporting::Event::Type(0xfc7db95eu, GetHash()),
                          pkUnit->GetComponentID(), 0);

    Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_JUMP);
    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), target, 5, 0);
    GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
    pkUnit->EditFormation()->FinishMoves();
    pkUnit->SetEligibleToHeal(pkUnit->GetHealthModifiers().CanHealAfterAction());
    Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    BaseHandler::Start(pkUnit, kCommand);
    Operations::Manager::Edit().UpdateAutomation(pkUnit);
}

// Linux XP2 RVA 0x2d8b120
SharedParameters::InstanceRef Jump::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.cpp",
        235, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8a9d0
GameCore::UnitCommandTypes Jump::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::MOVE_JUMP);
}

// Linux XP2 RVA 0x2d8b090
bool Jump::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d8b390
Jump::ClassParameters* Jump::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d8b380
const Jump::ClassParameters* Jump::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
