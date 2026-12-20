#include "GameCore/Unit/Operations/PillageRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5e30
void PillageRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da5e60
PillageRoute * PillageRoute::Create() {
    return new PillageRoute();
}

// Linux XP2 RVA 0x2da5ea0
UnitOperationTypes PillageRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da5ed0
PillageRoute::PillageRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da61f0
Types::TypeHash PillageRoute::GetOperationHash() {
    return Types::TypeHash::PILLAGE_ROUTE;
}

} // namespace GameCore::Unit::Operations
