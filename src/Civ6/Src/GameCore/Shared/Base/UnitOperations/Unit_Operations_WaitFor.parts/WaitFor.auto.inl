#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
namespace GameCore::Unit::Operations {
inline WaitFor * WaitFor::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_WaitFor.cpp"),
        22, 51, 0) WaitFor();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes WaitFor::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline WaitFor::WaitFor() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline void WaitFor::Insert(Unit::Instance * pkUnit, Unit::Instance * pkWaitForUnit) {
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
}
namespace GameCore::Unit::Operations {
inline WaitFor::ClassParameters * WaitFor::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const WaitFor::ClassParameters * WaitFor::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
