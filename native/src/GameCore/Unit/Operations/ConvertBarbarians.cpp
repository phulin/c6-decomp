#include "GameCore/Unit/Operations/ConvertBarbarians.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9b280
void ConvertBarbarians::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9b2b0
ConvertBarbarians * ConvertBarbarians::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.cpp",
        28, 51, 0) ConvertBarbarians();
}

// Linux XP2 RVA 0x2d9b2f0
UnitOperationTypes ConvertBarbarians::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
