#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5350
void BuildRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5380
BuildRoute * BuildRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildRoute.cpp",
        36, 51, 0) BuildRoute();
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

} // namespace GameCore::Unit::Operations::XP2
