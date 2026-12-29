#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RouteTo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RouteTo.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab360
void RouteTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dab420
bool RouteTo::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2dab430
bool RouteTo::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    const auto & location = pkUnit->GetLocation();
    const auto * parameters = GetParameters(kNode.pkParameters.get());
    static_cast<void>(location == parameters->AsLocation());
    return false;
}

// Linux XP2 RVA 0x2dab490
bool RouteTo::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return MoveTo::ChangeSelectionCycle(pkUnit);
}

// Linux XP2 RVA 0x2dab4a0
const Map::Plot::Instance * RouteTo::GetTargetPlot(Unit::Instance * pkUnit, const Node & kNode) const {
    return Context::Globals::GetMap()->GetPlot(
        GetParameters(kNode.pkParameters.get())->AsLocation());
}

// Linux XP2 RVA 0x2dab500
int RouteTo::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    const Map::Plot::Instance * targetPlot = GetTargetPlot(pkUnit, kNode);
    if (targetPlot != nullptr && pkUnit->GetLocation() == targetPlot->GetLocation()) {
        return iBaseTime + iSteps;
    }
    return iBaseTime < 3 ? iBaseTime : 2;
}

// Linux XP2 RVA 0x2dab580
bool RouteTo::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2dab590
void RouteTo::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (!pkUnit->CanMove()) {
        return;
    }
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    Reporting::Event::Send(0x4b28bc37u, pkUnit->GetComponentID());
}

// Linux XP2 RVA 0x2dab620
SharedParameters::InstanceRef RouteTo::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_RouteTo.cpp"),
        109, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
