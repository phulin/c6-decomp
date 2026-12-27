#include "GameCore/Unit/Operations/RepairRoute.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RepairRoute.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa860
void RepairRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa890
RepairRoute * RepairRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RepairRoute.cpp",
        24, 51, 0) RepairRoute();
}

// Linux XP2 RVA 0x2daa8d0
UnitOperationTypes RepairRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa900
RepairRoute::RepairRoute() {
    m_uiOperationTypeHash = GetOperationHash();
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
