#include "GameCore/Unit/Operations/XP1/SpyCounterspy.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dba570
void SpyCounterspy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dba5a0
SpyCounterspy * SpyCounterspy::Create() {
    return new SpyCounterspy();
}

// Linux XP2 RVA 0x2dba610
UnitOperationTypes SpyCounterspy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba640
SpyCounterspy::SpyCounterspy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbaa20
Types::TypeHash SpyCounterspy::GetOperationHash() {
    return Types::TypeHash::SPY_COUNTERSPY;
}

} // namespace GameCore::Unit::Operations::XP1
