#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e7e0
void FoundReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9e810
FoundReligion * FoundReligion::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.cpp",
        44, 51, 0) FoundReligion();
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

} // namespace GameCore::Unit::Operations
