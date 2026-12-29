#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RepairRoute.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RepairRoute.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa860
void RepairRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa930
bool RepairRoute::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return pkUnit != nullptr && pkPlot != nullptr && pkUnit->GetBuildCharges() > 0 && !pkUnit->IsGreatPerson() && pkUnit->CanMove() && pkPlot->IsRoute() && pkPlot->IsRoutePillaged();
}

// Linux XP2 RVA 0x2daa990
void RepairRoute::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (pkUnit->GetPlot() != nullptr && pkUnit->GetPlot()->IsRoute()) {
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), static_cast<int>(pkUnit->GetPlot()->GetRouteType()));
        Context::Globals::EditMap()->GetRouteBuilder().SetRoutePillaged(pkUnit->GetLocation(), false);
        pkUnit->FinishMoves();
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

} // namespace GameCore::Unit::Operations
