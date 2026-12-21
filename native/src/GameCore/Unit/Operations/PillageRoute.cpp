#include "GameCore/Unit/Operations/PillageRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5e30
void PillageRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da5e60
PillageRoute * PillageRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PillageRoute.cpp",
        30, 51, 0) PillageRoute();
}

// Linux XP2 RVA 0x2da5ea0
UnitOperationTypes PillageRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da5ed0
PillageRoute::PillageRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
