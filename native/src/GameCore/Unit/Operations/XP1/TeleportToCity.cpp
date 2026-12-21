#include "GameCore/Unit/Operations/XP1/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1c10
void TeleportToCity::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1c40
TeleportToCity * TeleportToCity::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_TeleportToCity.cpp",
        34, 51, 0) TeleportToCity();
}

// Linux XP2 RVA 0x2dc1cb0
UnitOperationTypes TeleportToCity::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc1ce0
TeleportToCity::TeleportToCity() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
