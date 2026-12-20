#include "GameCore/Unit/Operations/RepairRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa860
void RepairRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa890
RepairRoute * RepairRoute::Create() {
    return new RepairRoute();
}

// Linux XP2 RVA 0x2daa8d0
UnitOperationTypes RepairRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa900
RepairRoute::RepairRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daaa50
Types::TypeHash RepairRoute::GetOperationHash() {
    return Types::TypeHash::REPAIR_ROUTE;
}

} // namespace GameCore::Unit::Operations
