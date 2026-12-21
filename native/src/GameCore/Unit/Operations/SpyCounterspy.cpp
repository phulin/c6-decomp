#include "GameCore/Unit/Operations/SpyCounterspy.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2dadb30
void SpyCounterspy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dadb60
SpyCounterspy * SpyCounterspy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.cpp",
        36, 51, 0) SpyCounterspy();
}

// Linux XP2 RVA 0x2dadbd0
UnitOperationTypes SpyCounterspy::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dadc00
SpyCounterspy::SpyCounterspy() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dae0e0
SharedParameters::InstanceRef SpyCounterspy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.cpp",
        167, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dae170
bool SpyCounterspy::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dae190
bool SpyCounterspy::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dae3c0
int SpyCounterspy::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
}

// Linux XP2 RVA 0x2dae510
bool SpyCounterspy::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    Rules::Espionage::Get().ResetSpyData(pkUnit);
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dae5c0
SpyCounterspy::ClassParameters * SpyCounterspy::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dae5d0
const SpyCounterspy::ClassParameters * SpyCounterspy::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
