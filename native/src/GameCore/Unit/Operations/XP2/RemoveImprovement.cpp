#include "GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc78e0
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7910
RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveImprovement.cpp",
        32, 51, 0) RemoveImprovement();
}

// Linux XP2 RVA 0x2dc7980
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
