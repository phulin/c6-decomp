#include "GameCore/Unit/Operations/WaitFor.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/BaseHandler.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/WaitFor.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dba0a0
void WaitFor::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dba0d0
WaitFor * WaitFor::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.cpp",
        22, 51, 0) WaitFor();
}

// Linux XP2 RVA 0x2dba110
UnitOperationTypes WaitFor::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba140
WaitFor::WaitFor() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dba170
bool WaitFor::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    const auto * pWaitForUnit = Unit::CManager::EditUnit(GetParameters(kNode.pkParameters.get())->AsUnitID());
    if (pWaitForUnit && pWaitForUnit->IsBusy()) {
        Manager::Edit().SetTimer(pkUnit, 1);
    } else {
        kCallerData.bDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2dba1f0
void WaitFor::Insert(Unit::Instance * pkUnit, Unit::Instance * pkWaitForUnit) {
    const WaitFor * pHandler = static_cast<const WaitFor *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (pHandler) {
        Node kOperationNode;
        kOperationNode.eOperation = pHandler->GetType();
        kOperationNode.pkParameters = pHandler->MakeParameters();
        pHandler->EditParameters(kOperationNode.pkParameters.get())->SetAsUnitID(pkWaitForUnit->GetComponentID());
        kOperationNode.iFlags = 0;
        Manager::Edit().GetPushNodeDefaults(kOperationNode, pkUnit);
        auto & kQueue = Manager::Edit().GetQueue(pkUnit);
        kQueue.PushFront(kOperationNode);
        Reporting::Event::Send(0x15c35863u, pkUnit->GetComponentID(), static_cast<int>(kOperationNode.eOperation));
    }
}

// Linux XP2 RVA 0x2dba360
SharedParameters::InstanceRef WaitFor::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.cpp",
        78, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dba4c0
bool WaitFor::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2dba4d0
WaitFor::ClassParameters * WaitFor::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dba4e0
const WaitFor::ClassParameters * WaitFor::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
