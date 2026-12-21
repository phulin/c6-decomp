#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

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
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.cpp",
        34, 51, 0) SpreadReligion();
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

} // namespace GameCore::Unit::Operations
