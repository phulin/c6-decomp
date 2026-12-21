#include "GameCore/Unit/Operations/WaitFor.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dba0a0
void WaitFor::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dba0d0
WaitFor * WaitFor::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.cpp",
        22, 51, 0) WaitFor();
}

// Linux XP2 RVA 0x2dba110
UnitOperationTypes WaitFor::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dba140
WaitFor::WaitFor() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dba360
SharedParameters::InstanceRef WaitFor::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.cpp",
        78, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dba4c0
bool WaitFor::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2dba4d0
WaitFor::ClassParameters * WaitFor::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dba4e0
const WaitFor::ClassParameters * WaitFor::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
