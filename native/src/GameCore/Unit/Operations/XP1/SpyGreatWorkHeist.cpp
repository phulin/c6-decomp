#include "GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe190
void SpyGreatWorkHeist::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe1c0
SpyGreatWorkHeist * SpyGreatWorkHeist::Create() {
    return new SpyGreatWorkHeist();
}

// Linux XP2 RVA 0x2dbe230
UnitOperationTypes SpyGreatWorkHeist::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe260
SpyGreatWorkHeist::SpyGreatWorkHeist() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
