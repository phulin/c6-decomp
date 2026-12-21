#include "GameCore/Unit/Operations/XP1/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc08d0
void SpySabotageProduction::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0900
SpySabotageProduction * SpySabotageProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySabotageProduction.cpp",
        35, 51, 0) SpySabotageProduction();
}

// Linux XP2 RVA 0x2dc0970
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc09a0
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
