#include "GameCore/Unit/Operations/ClearContamination.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99bc0
void ClearContamination::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99bf0
ClearContamination * ClearContamination::Create() {
    return new ClearContamination();
}

// Linux XP2 RVA 0x2d99c30
UnitOperationTypes ClearContamination::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d99c60
ClearContamination::ClearContamination() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d99f00
Request ClearContamination::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2d99f20
Types::TypeHash ClearContamination::GetOperationHash() {
    return Types::TypeHash::CLEAR_CONTAMINATION;
}

} // namespace GameCore::Unit::Operations
