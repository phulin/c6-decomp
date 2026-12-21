#include "GameCore/Unit/Operations/AutomateExplore.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95da0
void AutomateExplore::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95dd0
AutomateExplore * AutomateExplore::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AutomateExplore.cpp",
        31, 51, 0) AutomateExplore();
}

// Linux XP2 RVA 0x2d95e10
UnitOperationTypes AutomateExplore::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d95e40
AutomateExplore::AutomateExplore() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d963a0
bool AutomateExplore::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d963b0
SharedParameters::InstanceRef AutomateExplore::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AutomateExplore.cpp",
        161, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d96470
AutomateExplore::ClassParameters * AutomateExplore::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d96480
const AutomateExplore::ClassParameters * AutomateExplore::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
