#pragma once
#include "GameCore/Unit/Operations/WaitFor.hpp"
#include "FAutoVariableAccess.inl"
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
namespace GameCore::Unit::Operations {
inline WaitFor * WaitFor::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.cpp",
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
