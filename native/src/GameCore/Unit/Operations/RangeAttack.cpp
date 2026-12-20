#include "GameCore/Unit/Operations/RangeAttack.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6c20
void RangeAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da6c50
RangeAttack * RangeAttack::Create() {
    return new RangeAttack();
}

// Linux XP2 RVA 0x2da6c90
UnitOperationTypes RangeAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6cc0
RangeAttack::RangeAttack() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da7470
bool RangeAttack::MakeRequest(const PlotCoord & kLocation, Request * pkRequest) {
    const auto *handler = static_cast<const RangeAttack *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2da7530
SharedParameters::InstanceRef RangeAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2da7770
Types::TypeHash RangeAttack::GetOperationHash() {
    return Types::TypeHash::RANGE_ATTACK;
}

// Linux XP2 RVA 0x2da7800
RangeAttack::ClassParameters * RangeAttack::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da7810
const RangeAttack::ClassParameters * RangeAttack::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
