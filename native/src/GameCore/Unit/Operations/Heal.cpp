#include "GameCore/Unit/Operations/Heal.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9fba0
void Heal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9fbd0
Heal * Heal::Create() {
    return new Heal();
}

// Linux XP2 RVA 0x2d9fc10
UnitOperationTypes Heal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc40
Heal::Heal() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9ff70
Types::TypeHash Heal::GetOperationHash() {
    return Types::TypeHash::HEAL;
}

} // namespace GameCore::Unit::Operations
