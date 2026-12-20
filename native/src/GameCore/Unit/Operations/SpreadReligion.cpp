#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d00
SpreadReligion::ClassParameters * SpreadReligion::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da9d10
const SpreadReligion::ClassParameters * SpreadReligion::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2daccf0
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dacd20
SpreadReligion * SpreadReligion::Create() {
    return new SpreadReligion();
}

// Linux XP2 RVA 0x2dacd60
UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dacd90
SpreadReligion::SpreadReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dadaa0
Request SpreadReligion::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2dadac0
Types::TypeHash SpreadReligion::GetOperationHash() {
    return Types::TypeHash::SPREAD_RELIGION;
}

} // namespace GameCore::Unit::Operations
