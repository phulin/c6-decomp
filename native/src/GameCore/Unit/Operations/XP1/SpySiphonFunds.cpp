#include "GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc0ce0
void SpySiphonFunds::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc0d10
SpySiphonFunds * SpySiphonFunds::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySiphonFunds.cpp",
        36, 51, 0) SpySiphonFunds();
}

// Linux XP2 RVA 0x2dc0d80
UnitOperationTypes SpySiphonFunds::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc0db0
SpySiphonFunds::SpySiphonFunds() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1
