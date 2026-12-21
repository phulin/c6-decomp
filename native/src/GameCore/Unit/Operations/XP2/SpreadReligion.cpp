#include "GameCore/Unit/Operations/XP2/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8550
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc8580
SpreadReligion * SpreadReligion::Create() {
    return new SpreadReligion();
}

// Linux XP2 RVA 0x2dc85f0
UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc8620
SpreadReligion::SpreadReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
