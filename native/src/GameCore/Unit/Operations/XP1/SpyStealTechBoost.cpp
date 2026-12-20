#include "GameCore/Unit/Operations/XP1/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc10f0
void SpyStealTechBoost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1120
SpyStealTechBoost * SpyStealTechBoost::Create() {
    return new SpyStealTechBoost();
}

// Linux XP2 RVA 0x2dc1190
UnitOperationTypes SpyStealTechBoost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc11c0
SpyStealTechBoost::SpyStealTechBoost() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc15b0
Types::TypeHash SpyStealTechBoost::GetOperationHash() {
    return Types::TypeHash::SPY_STEAL_TECH_BOOST;
}

} // namespace GameCore::Unit::Operations::XP1
