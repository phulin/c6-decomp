#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db76d0
void SwapUnits::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db7700
SwapUnits * SwapUnits::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.cpp",
        21, 51, 0) SwapUnits();
}

// Linux XP2 RVA 0x2db7740
UnitOperationTypes SwapUnits::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db7770
SwapUnits::SwapUnits() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db7b30
SharedParameters::InstanceRef SwapUnits::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.cpp",
        90, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db7eb0
SwapUnits::ClassParameters * SwapUnits::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db7ec0
const SwapUnits::ClassParameters * SwapUnits::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
