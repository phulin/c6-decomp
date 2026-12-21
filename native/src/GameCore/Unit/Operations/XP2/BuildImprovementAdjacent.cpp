#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc3ab0
void BuildImprovementAdjacent::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc3ae0
BuildImprovementAdjacent * BuildImprovementAdjacent::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.cpp",
        49, 51, 0) BuildImprovementAdjacent();
}

// Linux XP2 RVA 0x2dc3b20
UnitOperationTypes BuildImprovementAdjacent::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc3cc0
BuildImprovementAdjacent::BuildImprovementAdjacent() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc4b70
bool BuildImprovementAdjacent::MakeRequest(ImprovementTypes eImprovement, const PlotCoord & kTargetLocation, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovementAdjacent *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kTargetLocation);
    handler->EditParameters(pkRequest->pkParameters.get())->eImprovementType = eImprovement;
    return true;
}

// Linux XP2 RVA 0x2dc4c60
SharedParameters::InstanceRef BuildImprovementAdjacent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.cpp",
        556, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dc5280
BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dc5290
const BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations::XP2
