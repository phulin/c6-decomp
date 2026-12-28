#pragma once
#include "GameCore/Unit/Operations/XP2/BuildImprovement.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/ImprovementTypeHash.inl"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovement * BuildImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovement.cpp",
        56, 51, 0) BuildImprovement();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes BuildImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovement::BuildImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}
}
namespace GameCore::Unit::Operations::XP2 {
inline bool BuildImprovement::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const BuildImprovement *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (!handler) return false;
    pkRequest->eOperation = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetAsRequestImprovementType(pkRequest, improvement);
    return true;
}
}
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP2 {
inline const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
