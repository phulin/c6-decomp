#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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

// Linux XP2 RVA 0x2dba0d0
WaitFor * WaitFor::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_WaitFor.cpp"),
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

} // namespace GameCore::Unit::Operations
