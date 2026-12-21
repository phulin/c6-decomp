#include "GameCore/Unit/Operations/ClearContamination.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d99bc0
void ClearContamination::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d99bf0
ClearContamination * ClearContamination::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ClearContamination.cpp",
        33, 51, 0) ClearContamination();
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

} // namespace GameCore::Unit::Operations
