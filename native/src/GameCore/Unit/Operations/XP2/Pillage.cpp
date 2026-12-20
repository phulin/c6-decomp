#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6cd0
void Pillage::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc6d00
Pillage * Pillage::Create() {
    return new Pillage();
}

// Linux XP2 RVA 0x2dc6d70
UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc6da0
Pillage::Pillage() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc7280
Types::TypeHash Pillage::GetOperationHash() {
    return Types::TypeHash::PILLAGE;
}

} // namespace GameCore::Unit::Operations::XP2
