#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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

// Linux XP2 RVA 0x2da4e40
MoveToUnit * MoveToUnit::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_MoveToUnit.cpp"),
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

} // namespace GameCore::Unit::Operations
