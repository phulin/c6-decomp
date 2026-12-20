#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da51e0
void Pillage::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da5210
Pillage * Pillage::Create() {
    return new Pillage();
}

// Linux XP2 RVA 0x2da5250
UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da53c0
Pillage::Pillage() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da5bb0
ImprovementTypes Pillage::GetRequestImprovementType(const SharedParameters::InstanceRef pkOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x2da5bd0
void Pillage::SetAsRequestImprovementType(SharedParameters::InstanceRef pkOperationRequest, ImprovementTypes improvement) {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2da5be0
SharedParameters::InstanceRef Pillage::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2da5c70
Request Pillage::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da5c90
Types::TypeHash Pillage::GetOperationHash() {
    return Types::TypeHash::PILLAGE;
}

// Linux XP2 RVA 0x2da5db0
Pillage::ClassParameters * Pillage::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da5dc0
const Pillage::ClassParameters * Pillage::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
