#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daaa80
void RestRepair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daaab0
RestRepair * RestRepair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.cpp",
        33, 51, 0) RestRepair();
}

// Linux XP2 RVA 0x2daaaf0
UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daab20
RestRepair::RestRepair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dab110
Request RestRepair::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
