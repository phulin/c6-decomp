#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8a910
void Jump::Register() {
    Manager{}.Edit().Register(Create());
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

    if (targetPlots.size() != 0) {
        if (pkResults) {
            pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
        }
        return true;
    }
    return false;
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
    if (formation->GetUnitCount() > 1) {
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
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("Unit_Commands_Jump.cpp"),
        235, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8a990
Jump* Jump::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("Unit_Commands_Jump.cpp"),
        37, 51, 0) Jump();
}

// Linux XP2 RVA 0x2d8a9d0
GameCore::UnitCommandTypes Jump::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::MOVE_JUMP);
}

// Linux XP2 RVA 0x2d8a9f0
Jump::Jump() {
    m_uiCommandTypeHash = Types::MOVE_JUMP;
}

// Linux XP2 RVA 0x2d8b090
bool Jump::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

} // namespace GameCore::Unit::Commands
