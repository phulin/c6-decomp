#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daaa80
void RestRepair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daaab0
RestRepair * RestRepair::Create() {
    return new RestRepair();
}

// Linux XP2 RVA 0x2daaaf0
UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daab20
RestRepair::RestRepair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dab110
Request RestRepair::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2dab1c0
Types::TypeHash RestRepair::GetOperationHash() {
    return Types::TypeHash::REST_REPAIR;
}

} // namespace GameCore::Unit::Operations
