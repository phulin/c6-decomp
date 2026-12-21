#include "GameCore/Unit/Operations/Repair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa0c0
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa0f0
Repair * Repair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.cpp",
        33, 51, 0) Repair();
}

// Linux XP2 RVA 0x2daa130
UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa280
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daa710
Repair::ClassParameters::ClassParameters() : eImprovementType(ImprovementTypes::NO_IMPROVEMENT) {}

// Linux XP2 RVA 0x2daa590
bool Repair::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const Repair *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->eImprovementType = improvement;
    return true;
}

// Linux XP2 RVA 0x2daa660
SharedParameters::InstanceRef Repair::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.cpp",
        242, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2daa7e0
Repair::ClassParameters * Repair::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2daa7f0
const Repair::ClassParameters * Repair::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
