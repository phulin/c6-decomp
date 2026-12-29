#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/WaitFor.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dba0a0
void WaitFor::Register() {
    Manager::Edit().Register(Create());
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

// Linux XP2 RVA 0x2dba360
SharedParameters::InstanceRef WaitFor::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_WaitFor.cpp"),
        78, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dba4c0
bool WaitFor::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

} // namespace GameCore::Unit::Operations
