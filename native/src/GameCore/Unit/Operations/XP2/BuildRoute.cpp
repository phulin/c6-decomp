#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5350
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5380
BuildRoute * BuildRoute::Create() {
    return new BuildRoute();
}

// Linux XP2 RVA 0x2dc53f0
UnitOperationTypes BuildRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc5420
BuildRoute::BuildRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc5c90
bool BuildRoute::MakeRequest(Request * pkRequest) {
    const auto *handler = static_cast<const BuildRoute *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    return true;
}

// Linux XP2 RVA 0x2dc5d30
Types::TypeHash BuildRoute::GetOperationHash() {
    return Types::TypeHash::BUILD_ROUTE;
}

} // namespace GameCore::Unit::Operations::XP2
