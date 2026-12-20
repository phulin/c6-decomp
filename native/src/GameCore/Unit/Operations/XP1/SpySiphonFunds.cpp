#include "GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0ce0
void SpySiphonFunds::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0d10
SpySiphonFunds * SpySiphonFunds::Create() {
    return new SpySiphonFunds();
}

// Linux XP2 RVA 0x2dc0d80
UnitOperationTypes SpySiphonFunds::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc0db0
SpySiphonFunds::SpySiphonFunds() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc10c0
Types::TypeHash SpySiphonFunds::GetOperationHash() {
    return Types::TypeHash::SPY_SIPHON_FUNDS;
}

} // namespace GameCore::Unit::Operations::XP1
