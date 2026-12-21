#include "GameCore/Unit/Operations/LaunchInquisition.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ffa0
void LaunchInquisition::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9ffd0
LaunchInquisition * LaunchInquisition::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_LaunchInquisition.cpp",
        32, 51, 0) LaunchInquisition();
}

// Linux XP2 RVA 0x2da0010
UnitOperationTypes LaunchInquisition::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
