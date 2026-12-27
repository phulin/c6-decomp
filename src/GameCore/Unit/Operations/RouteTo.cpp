#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/RouteTo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RouteTo.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dab390
GameCore::Unit::Operations::RouteTo * RouteTo::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RouteTo.cpp",
        22, 51, 0) RouteTo();
}

// Linux XP2 RVA 0x2dab360
void RouteTo::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dab3d0
UnitOperationTypes RouteTo::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dab400
RouteTo::RouteTo() {
    m_uiOperationTypeHash = Types::TypeHash::ROUTE_TO;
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RouteTo.cpp",
        109, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dab6e0
RouteTo::ClassParameters * RouteTo::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dab6f0
const RouteTo::ClassParameters * RouteTo::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
