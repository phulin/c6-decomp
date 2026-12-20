#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d98c90
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d98cc0
BuildRoute * BuildRoute::Create() {
    return new BuildRoute();
}

// Linux XP2 RVA 0x2d98d00
UnitOperationTypes BuildRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d98e40
BuildRoute::BuildRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d991c0
RouteTypes BuildRoute::GetRequestRouteType(const SharedParameters::InstanceRef pkOperationRequest) const {
    const auto *parameters = static_cast<const ClassParameters *>(pkOperationRequest.get());
    return parameters ? parameters->eRouteType : RouteTypes::NO_ROUTE;
}

// Linux XP2 RVA 0x2d991e0
void BuildRoute::SetAsRequestRouteType(SharedParameters::InstanceRef pkOperationRequest, RouteTypes eRouteType) const {
    if (pkOperationRequest) static_cast<ClassParameters *>(pkOperationRequest.get())->eRouteType = eRouteType;
}

// Linux XP2 RVA 0x2d991f0
SharedParameters::InstanceRef BuildRoute::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2d99280
Types::TypeHash BuildRoute::GetOperationHash() {
    return Types::TypeHash::BUILD_ROUTE;
}

} // namespace GameCore::Unit::Operations
