#include "GameCore/Unit/Operations/XP1/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08d0
void SpySabotageProduction::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0900
SpySabotageProduction * SpySabotageProduction::Create() {
    return new SpySabotageProduction();
}

// Linux XP2 RVA 0x2dc0970
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc0cb0
Types::TypeHash SpySabotageProduction::GetOperationHash() {
    return Types::TypeHash::SPY_SABOTAGE_PRODUCTION;
}

} // namespace GameCore::Unit::Operations::XP1
