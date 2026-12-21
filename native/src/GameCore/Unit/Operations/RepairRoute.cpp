#include "GameCore/Unit/Operations/RepairRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daa860
void RepairRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa890
RepairRoute * RepairRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RepairRoute.cpp",
        24, 51, 0) RepairRoute();
}

// Linux XP2 RVA 0x2daa8d0
UnitOperationTypes RepairRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa900
RepairRoute::RepairRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
