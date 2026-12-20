#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7b60
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7b90
Repair * Repair::Create() {
    return new Repair();
}

// Linux XP2 RVA 0x2dc7c00
UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7c30
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc7ed0
Types::TypeHash Repair::GetOperationHash() {
    return Types::TypeHash::REPAIR;
}

} // namespace GameCore::Unit::Operations::XP2
