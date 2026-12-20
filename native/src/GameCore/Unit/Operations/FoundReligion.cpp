#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e7e0
void FoundReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e810
FoundReligion * FoundReligion::Create() {
    return new FoundReligion();
}

// Linux XP2 RVA 0x2d9e850
UnitOperationTypes FoundReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9e880
FoundReligion::FoundReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9efd0
Request FoundReligion::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2d9eff0
Types::TypeHash FoundReligion::GetOperationHash() {
    return Types::TypeHash::FOUND_RELIGION;
}

} // namespace GameCore::Unit::Operations
