#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9f030
void HarvestResource::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9f060
HarvestResource * HarvestResource::Create() {
    return new HarvestResource();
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

// Linux XP2 RVA 0x2d9fb60
Types::TypeHash HarvestResource::GetOperationHash() {
    return Types::TypeHash::HARVEST_RESOURCE;
}

} // namespace GameCore::Unit::Operations
