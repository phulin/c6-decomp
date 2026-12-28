#pragma once
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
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
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementCollection.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_MODECollection.hpp"
#include "GameCore/Definition/Improvement_MODEReference.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitReferenceCollection.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FixedPointBufferVector.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations {
inline void BuildImprovement::Register() {
    Manager::Edit().Register(Create());
}
}
namespace GameCore::Unit::Operations {
inline BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        53, 51, 0) BuildImprovement();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Unit::Operations {
inline void BuildImprovement::SetAsRequestImprovementType(Request * pkOperationRequest, ImprovementTypes improvement) const {
    if (!pkOperationRequest) return;
    if (!pkOperationRequest->pkParameters) pkOperationRequest->pkParameters = MakeParameters();
    EditParameters(pkOperationRequest->pkParameters.get())->eImprovementType = improvement;
}
}
namespace GameCore::Unit::Operations {
inline SharedParameters::InstanceRef BuildImprovement::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.cpp",
        686, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Operations {
inline BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
