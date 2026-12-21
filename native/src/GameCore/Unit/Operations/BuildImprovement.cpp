#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d98720
GameCore::Unit::Operations::Types::TypeHash BuildImprovement::GetOperationHash() {
    return Types::TypeHash::BUILD_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d970e0
void BuildImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d97110
BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        53, 51, 0) BuildImprovement();
}

// Linux XP2 RVA 0x2d97150
UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d972c0
BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d98520
ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d98540
void BuildImprovement::SetAsRequestImprovementType(Request * pkOperationRequest, ImprovementTypes improvement) const {
    if (!pkOperationRequest) return;
    if (!pkOperationRequest->pkParameters) pkOperationRequest->pkParameters = MakeParameters();
    EditParameters(pkOperationRequest->pkParameters.get())->eImprovementType = improvement;
}

// Linux XP2 RVA 0x2d985d0
bool BuildImprovement::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovement *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetAsRequestImprovementType(pkRequest, improvement);
    return true;
}

// Linux XP2 RVA 0x2d98690
SharedParameters::InstanceRef BuildImprovement::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        686, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d98940
BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d98950
const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
