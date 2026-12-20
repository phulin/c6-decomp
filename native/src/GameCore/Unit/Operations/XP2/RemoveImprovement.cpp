#include "GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc78e0
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7910
RemoveImprovement * RemoveImprovement::Create() {
    return new RemoveImprovement();
}

// Linux XP2 RVA 0x2dc7980
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc7b30
Types::TypeHash RemoveImprovement::GetOperationHash() {
    return Types::TypeHash::REMOVE_IMPROVEMENT;
}

} // namespace GameCore::Unit::Operations::XP2
