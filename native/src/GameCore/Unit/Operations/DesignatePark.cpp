#include "GameCore/Unit/Operations/DesignatePark.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c480
void DesignatePark::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9c4b0
DesignatePark * DesignatePark::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.cpp",
        36, 51, 0) DesignatePark();
}

// Linux XP2 RVA 0x2d9c4f0
UnitOperationTypes DesignatePark::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9c520
DesignatePark::DesignatePark() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9c920
SharedParameters::InstanceRef DesignatePark::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.cpp",
        138, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9c9f0
DesignatePark::ClassParameters * DesignatePark::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9ca00
const DesignatePark::ClassParameters * DesignatePark::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
