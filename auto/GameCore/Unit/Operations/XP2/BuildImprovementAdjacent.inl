#pragma once
#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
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
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "Types/Vector.inl"
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovementAdjacent * BuildImprovementAdjacent::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.cpp",
        49, 51, 0) BuildImprovementAdjacent();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes BuildImprovementAdjacent::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovementAdjacent::BuildImprovementAdjacent() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::EditParameters(
    SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP2 {
inline const BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::GetParameters(
    const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
