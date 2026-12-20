#include "GameCore/Unit/Operations/ConvertBarbarians.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b280
void ConvertBarbarians::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b2b0
ConvertBarbarians * ConvertBarbarians::Create() {
    return new ConvertBarbarians();
}

// Linux XP2 RVA 0x2d9b2f0
UnitOperationTypes ConvertBarbarians::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9b900
Types::TypeHash ConvertBarbarians::GetOperationHash() {
    return Types::TypeHash::CONVERT_BARBARIANS;
}

} // namespace GameCore::Unit::Operations
