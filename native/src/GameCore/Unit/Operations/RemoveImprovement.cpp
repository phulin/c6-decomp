#include "GameCore/Unit/Operations/RemoveImprovement.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d20
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9d50
RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.cpp",
        30, 51, 0) RemoveImprovement();
}

// Linux XP2 RVA 0x2da9d90
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da9dc0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daa070
Request RemoveImprovement::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
