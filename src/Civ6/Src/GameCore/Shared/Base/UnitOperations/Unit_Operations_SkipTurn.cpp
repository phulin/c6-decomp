#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/SkipTurn.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dac810
void SkipTurn::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daca30
Request SkipTurn::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2dac8e0
void SkipTurn::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_HOLD);
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dac950
bool SkipTurn::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->IsHuman()) {
        if (pkUnit->GetFortifyTurns() > 0) {
            return false;
        }
        if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_HOLD) {
            return false;
        }
        if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_SLEEP) {
            return false;
        }

        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const auto * formation = pkUnit->GetFormation();
        if (Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }
    }

    if (pkUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT) return pkUnit->GetEspionage().GetOperation() == UnitOperationTypes::NO_OPERATION;
    return false;
}

} // namespace GameCore::Unit::Operations
