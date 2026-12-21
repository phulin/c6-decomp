#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d98c90
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d98cc0
BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.cpp",
        30, 51, 0) BuildRoute();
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
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildRoute.cpp",
        206, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
