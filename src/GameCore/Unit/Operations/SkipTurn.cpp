#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/SkipTurn.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dac8b0
SkipTurn::SkipTurn()
{
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dac840
GameCore::Unit::Operations::SkipTurn * SkipTurn::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.cpp",
        23, 51, 0) SkipTurn();
}

// Linux XP2 RVA 0x2dac810
void SkipTurn::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dac880
UnitOperationTypes SkipTurn::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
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
        const auto unitCount = Placement::GetFriendlyUnitsOfTypeCount(formation, units, false);
        if (unitCount > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }
    }

    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) {
        return false;
    }
    return pkUnit->GetEspionage().GetOperation() == UnitOperationTypes::NO_OPERATION;
}

} // namespace GameCore::Unit::Operations
