#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b930
void Deploy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b960
Deploy * Deploy::Create() {
    return new Deploy();
}

// Linux XP2 RVA 0x2d9b9a0
UnitOperationTypes Deploy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b9d0
Deploy::Deploy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9c140
SharedParameters::InstanceRef Deploy::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2d9c1d0
bool Deploy::MakeRequest(PlotCoord location, Request * pkRequest) {
    const auto *handler = static_cast<const Deploy *>(Manager::Get().GetHandlerFromHash(Types::DEPLOY));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(location);
    return true;
}

// Linux XP2 RVA 0x2d9c420
Types::TypeHash Deploy::GetOperationHash() {
    return Types::TypeHash::DEPLOY;
}

// Linux XP2 RVA 0x2d9c460
Deploy::ClassParameters * Deploy::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9c470
const Deploy::ClassParameters * Deploy::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
