#include "GameCore/Unit/Operations/Repair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa0c0
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa0f0
Repair * Repair::Create() {
    return new Repair();
}

// Linux XP2 RVA 0x2daa130
UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa280
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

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
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2daa6e0
Types::TypeHash Repair::GetOperationHash() {
    return Types::TypeHash::REPAIR;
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
