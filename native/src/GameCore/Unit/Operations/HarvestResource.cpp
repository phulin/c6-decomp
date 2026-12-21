#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9f030
void HarvestResource::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9f060
HarvestResource * HarvestResource::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.cpp",
        46, 51, 0) HarvestResource();
}

// Linux XP2 RVA 0x2d9f0a0
UnitOperationTypes HarvestResource::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9f0d0
HarvestResource::HarvestResource() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9fb40
Request HarvestResource::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
