#include "GameCore/Unit/Operations/MoveToUnit.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da4e10
void MoveToUnit::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da4e40
MoveToUnit * MoveToUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.cpp",
        20, 51, 0) MoveToUnit();
}

// Linux XP2 RVA 0x2da4e80
UnitOperationTypes MoveToUnit::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da4eb0
MoveToUnit::MoveToUnit() {
    m_uiOperationTypeHash = GetOperationHash();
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
    if (!kRequest.pkParameters) {
        return false;
    }
    if (!GetParameters(kRequest.pkParameters.get())->AsUnitID().IsValid()) {
        return false;
    }

    const auto * pkTarget = Unit::CManager::GetUnit(GetParameters(kRequest.pkParameters.get())->AsUnitID());
    bool bCanStart = false;
    if (!pkTarget->IsImmobile()) {
        if (pkTarget != nullptr) {
            if (pkTarget->GetLocation() != pkPlot->GetLocation()) {
                bCanStart = true;
            }
        }
    }
    return bCanStart;
}

// Linux XP2 RVA 0x2da5030
bool MoveToUnit::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return MoveTo::ChangeSelectionCycle(pkUnit);
}

// Linux XP2 RVA 0x2da5100
SharedParameters::InstanceRef MoveToUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.cpp",
        136, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2da51c0
MoveToUnit::ClassParameters * MoveToUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da51d0
const MoveToUnit::ClassParameters * MoveToUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
