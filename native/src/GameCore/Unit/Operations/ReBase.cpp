#include "GameCore/Unit/Operations/ReBase.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da7940
void ReBase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da7970
ReBase * ReBase::Create() {
    return new ReBase();
}

// Linux XP2 RVA 0x2da79b0
UnitOperationTypes ReBase::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da79e0
ReBase::ReBase() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da8100
bool ReBase::MakeRequest(const PlotCoord & kLocation, Request * pkRequest) {
    const auto *handler = static_cast<const ReBase *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2da81c0
SharedParameters::InstanceRef ReBase::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2da8250
Types::TypeHash ReBase::GetOperationHash() {
    return Types::TypeHash::REBASE;
}

// Linux XP2 RVA 0x2da8280
ReBase::ClassParameters * ReBase::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da8290
const ReBase::ClassParameters * ReBase::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
