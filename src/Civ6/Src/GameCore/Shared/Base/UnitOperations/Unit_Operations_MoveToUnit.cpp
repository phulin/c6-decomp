#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/MoveToUnit.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da4e10
void MoveToUnit::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da4ee0
bool MoveToUnit::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2da4ef0
bool MoveToUnit::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    const auto * pkTarget = Unit::CManager::GetUnit(GetParameters(kNode.pkParameters.get())->AsUnitID());
    if (pkTarget != nullptr) {
        kCallerData.bDone = true;
    } else if (pkUnit->GetLocation() == pkTarget->GetLocation()) {
        kCallerData.bDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da4f60
const Map::Plot::Instance * MoveToUnit::GetTargetPlot(Unit::Instance * pkUnit, const Node & kNode) const {
    const auto * pkTarget = Unit::CManager::GetUnit(GetParameters(kNode.pkParameters.get())->AsUnitID());
    return pkTarget != nullptr ? pkTarget->GetPlot() : nullptr;
}

// Linux XP2 RVA 0x2da4fb0
int MoveToUnit::CalculateTimer(Unit::Instance * pkUnit, const Node & kNode, int iBaseTime, int iSteps) {
    const auto * pkPlot = GetTargetPlot(pkUnit, kNode);
    const bool bAtTarget = pkPlot != nullptr && pkUnit->GetLocation() == pkPlot->GetLocation();
    return bAtTarget ? iBaseTime + iSteps : (iBaseTime < 3 ? iBaseTime : 2);
}

// Linux XP2 RVA 0x2da5040
bool MoveToUnit::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
                          const Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
                          ResultsType * pkResults) const {
    if (kRequest.pkParameters && GetParameters(kRequest.pkParameters.get())->AsUnitID().IsValid()) {
        const auto * pTargetUnit = Unit::CManager::GetUnit(GetParameters(kRequest.pkParameters.get())->AsUnitID());
        if (pTargetUnit->IsImmobile()) return false;

        if (pTargetUnit != nullptr && pTargetUnit->GetLocation() != pkPlot->GetLocation())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da5030
bool MoveToUnit::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return MoveTo::ChangeSelectionCycle(pkUnit);
}

// Linux XP2 RVA 0x2da5100
SharedParameters::InstanceRef MoveToUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MoveToUnit.cpp"),
        136, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
