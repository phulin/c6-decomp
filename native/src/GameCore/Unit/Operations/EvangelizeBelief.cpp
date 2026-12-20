#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ccd0
void EvangelizeBelief::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9cd00
EvangelizeBelief * EvangelizeBelief::Create() {
    return new EvangelizeBelief();
}

// Linux XP2 RVA 0x2d9cd40
UnitOperationTypes EvangelizeBelief::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cd70
EvangelizeBelief::EvangelizeBelief() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9d090
Types::TypeHash EvangelizeBelief::GetOperationHash() {
    return Types::TypeHash::EVANGELIZE_BELIEF;
}

} // namespace GameCore::Unit::Operations
