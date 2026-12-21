#include "GameCore/Unit/Operations/Heal.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9fba0
void Heal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9fbd0
Heal * Heal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.cpp",
        25, 51, 0) Heal();
}

// Linux XP2 RVA 0x2d9fc10
UnitOperationTypes Heal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc40
Heal::Heal() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
