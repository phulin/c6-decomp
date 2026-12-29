#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI {

enum class CityEvent : int { DEFAULT = 0, UNIT_OR_BUILDING = 1, DISTRICT = 2, IMPROVEMENT = 3, WONDER = 4, UNDER_THREAT = 5, NUM_CITY_EVENTS = 6, };

} // namespace GameCore::AI

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"

#ifdef C6_LINUX
// XP2 keeps the exception cleanup when constructing a tracked PlotCoord.
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
extern template GameCore::TPlotCoord2<int>::TPlotCoord2(int, int);
#endif

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x1fd2e60
IStream& operator>>(IStream& stream, GameCore::AI::CityPlotEvaluation& value) {
    int version;
    stream >> version;
    stream >> value.m_index;
    stream >> value.m_plot;
    stream >> value.m_evaluateWonders;
    stream >> value.m_cityId;
    auto& evaluation = value.m_evaluation;
    evaluation.Resource = static_cast<GameCore::ResourceTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetResourceDefinitions()));
    evaluation.Feature = static_cast<GameCore::FeatureTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetFeatureDefinitions()));
    stream >> evaluation.Location;
    ReadArray(stream, evaluation.Neighbors, 6);
    stream >> evaluation.HasImprovement;
    stream >> evaluation.HasDistrict;
    stream >> evaluation.HasPillagedImprovement;
    stream >> evaluation.FeatureRemovable;
    stream >> evaluation.CanBuildImprovement;
    stream >> evaluation.CanBuildDistrict;
    stream >> evaluation.CanPlaceBuilding;
    stream >> evaluation.CanPurchase;
    stream >> evaluation.NeighborCanHaveDistrict;
    stream >> evaluation.Revealed;
    stream >> evaluation.Owned;
    stream >> evaluation.Worked;
    return stream;
}

// Linux XP2 RVA 0x1fd2d20
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlotEvaluation& value) {
    const int version = 1;
    stream << version;
    stream << value.m_index;
    stream << value.m_plot;
    stream << value.m_evaluateWonders;
    stream << value.m_cityId;
    const auto& evaluation = value.m_evaluation;
    WriteIndexToHash(stream, static_cast<unsigned int>(evaluation.Resource),
                     GameCore::Definitions::GetResourceDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(evaluation.Feature),
                     GameCore::Definitions::GetFeatureDefinitions());
    stream << evaluation.Location;
    WriteArray(stream, evaluation.Neighbors, 6);
    stream << evaluation.HasImprovement;
    stream << evaluation.HasDistrict;
    stream << evaluation.HasPillagedImprovement;
    stream << evaluation.FeatureRemovable;
    stream << evaluation.CanBuildImprovement;
    stream << evaluation.CanBuildDistrict;
    stream << evaluation.CanPlaceBuilding;
    stream << evaluation.CanPurchase;
    stream << evaluation.NeighborCanHaveDistrict;
    stream << evaluation.Revealed;
    stream << evaluation.Owned;
    stream << evaluation.Worked;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereq.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd5910
void CityPlotEvaluation::Initialize(const City::Instance * city, int plotIndex, int dataIndex,
    FixedPoint * districtInfo, FixedPoint * buildingInfo, FixedPoint * improvementInfo,
    FixedPoint * unitInfo, FixedPoint * projectInfo, CityPlotReservationInfo * reservationInfo) {
    m_index = plotIndex;
    m_cityId = city->GetComponentID();
    Context::Globals::GetGame()->GetMap();
    const auto * plot = City::CityHexspace::GetPlotFromCityIndex(city, plotIndex);
    if (plot) {
        m_plot = plot->GetLocation();
        m_evaluation.Location = m_plot;
    }

    const uint numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    m_evaluation.DistrictPresentValue = districtInfo + numDistricts * dataIndex;
    const uint numBuildings = Definitions::GetBuildingDefinitions().GetCount();
    m_evaluation.BuildingAdjacencyBonuses = buildingInfo + numBuildings * dataIndex;
    const uint numImprovements = Definitions::GetImprovementDefinitions().GetCount();
    m_evaluation.ImprovementPresentValue = improvementInfo + numImprovements * dataIndex;
    const uint numUnits = Definitions::GetUnitDefinitions().GetCount();
    if (plotIndex == 0) {
        m_evaluation.UnitPresentValue = unitInfo;
        m_evaluation.ProjectPresentValue = projectInfo;
    }
    m_evaluation.Reservation = reservationInfo + dataIndex;
    const auto level = Context::Globals::GetPlayer(city->GetOwner()).GetLevel();
    m_evaluateWonders = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint32_t>(level))->IsCanBuildWonders();
    (void)numUnits;
}

// Linux XP2 RVA 0x1fd3c40
void CityPlotEvaluation::Execute(const uint32_t) {
    if (!m_plot.IsValid()) return;

    const int SWITCH_DELAY = 10;
    uint numYields = Definitions::GetYieldDefinitions().GetCount();
    auto& info = m_evaluation;
    info.Location = m_plot;

    if (!info.Revealed) {
        const auto& playerVis = Context::Globals::GetPlayerVisibility(m_cityId.GetPlayer());
        if (!playerVis.IsRevealed(m_plot)) return;
        info.Revealed = true;
    }

    auto* game = Context::Globals::GetGame();
    const auto& map = game->GetMap();
    const auto* plot = map.GetPlot(m_plot);
    const auto* city = City::CManager::GetCity(m_cityId);
    const auto* const& cityPlanner = city->GetCityBuildAI().GetCityPlanner();
    const Definition::DistrictCollection& districts = Definitions::GetDistrictDefinitions();
    const auto& player = Context::Globals::GetPlayer(city->GetOwner());
    const auto discount = player.GetGrandStrategicAI().GetPlayerDiscount();
    const auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    int standardHorizon = globalAi.GetHorizon(ValueHorizon::STANDARD);
    int longHorizon = globalAi.GetHorizon(ValueHorizon::LONG);
    info.Owned = plot->GetOwner() == m_cityId.GetPlayer();
    info.Worked = plot->IsBeingWorked();
    info.Resource = Context::Globals::GetPlayer(m_cityId.GetPlayer()).GetResources().GetVisibleResource(
        plot->GetResourceType());
    info.Feature = plot->GetFeatureType();
    bool cityIsProducingSomething = !city->GetBuildQueue().IsEmpty();
    auto curProductionUnit = city->GetBuildQueue().GetCurrentProductionUnit();
    auto curProductionBuilding = city->GetBuildQueue().GetCurrentProductionBuilding();
    [[maybe_unused]] auto curProductionDistrict = city->GetBuildQueue().GetCurrentProductionDistrict();
    info.HasImprovement = plot->GetImprovementType() != static_cast<ImprovementTypes>(-1);
    if (info.HasImprovement) info.HasPillagedImprovement = plot->IsImprovementPillaged();

    if (info.Owned) {
        info.CanPurchase = false;
    } else {
        for (int i = 0; i < 6; ++i) {
            const auto* neighbor = map.GetAdjacentPlot(m_plot, static_cast<DirectionTypes>(i));
            if (neighbor && neighbor->GetOwner() == m_cityId.GetPlayer()) {
                info.CanPurchase = true;
                break;
            }
        }
    }

    if (plot->GetOwner() != static_cast<PlayerTypes>(-1) &&
        plot->GetCityAttributes().GetOwningCity() != city->GetComponentID()) {
        info.CanPurchase = false;
        info.CanBuildDistrict = false;
        std::fill_n(info.DistrictPresentValue, static_cast<ptrdiff_t>(districts.GetCount()), ValueManager::INVALID_PV);
        info.CanBuildImprovement = false;
        std::fill_n(info.ImprovementPresentValue, static_cast<ptrdiff_t>(Definitions::GetImprovementDefinitions().GetCount()),
            ValueManager::INVALID_PV);
        info.CanPlaceBuilding = false;
        std::fill_n(info.BuildingAdjacencyBonuses, static_cast<ptrdiff_t>(Definitions::GetBuildingDefinitions().GetCount()),
            ValueManager::INVALID_PV);
        return;
    }

    info.HasDistrict = plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) &&
        city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsComplete() &&
        !city->GetDistricts().GetDistrictAt(plot->GetIndex())->IsPillaged();

    if (info.HasDistrict || plot->IsImpassable() || plot->IsCanyon()) {
        if (info.CanBuildDistrict)
            std::fill_n(info.DistrictPresentValue, static_cast<ptrdiff_t>(districts.GetCount()), ValueManager::INVALID_PV);
        info.CanBuildDistrict = false;
    } else {
        const auto& builder = map.GetImprovementBuilder();
        (void)map.GetImprovementYields();
        for (const auto& districtDef : districts) {
            const int index = static_cast<int>(districtDef->GetCollectionIndex());
            const auto district = static_cast<DistrictTypes>(index);
            bool canBuildDistrict = !districtDef->IsOnePerCity() ||
                !city->GetDistricts().HasDistrict(district, false, false) ||
                city->GetDistricts().GetDistrict(district, false)->GetPlot() == plot;
            bool modifiedValidFeature = city->GetBuildQueue().GetValidFeatureForDistrict(
                district, plot->GetFeatureType());
            if (canBuildDistrict && !districtDef->IsInternalOnly() &&
                cityPlanner->GetDistrictPreference(district) != static_cast<BuildingPreference>(-1) &&
                player.GetDistricts().CanEverZone(district) &&
                (plot->GetCityAttributes().GetDistrictType() == district || builder.CanHaveDistrict(
                    plot, district, m_cityId.GetPlayer(), true, true, true, modifiedValidFeature, city))) {
                info.CanBuildDistrict = true;
                int timeToTech = districtDef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(districtDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = districtDef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(districtDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                int timeToPrereq = timeToTech > timeToCivic ? timeToTech : timeToCivic;
                timeToPrereq += city->GetBuildQueue().GetTurnsLeft(
                    district, static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), plot);
                if (timeToPrereq < 0) {
                    info.DistrictPresentValue[index] = ValueManager::INVALID_PV;
                } else {
                    info.DistrictPresentValue[index] = ValueManager::NetValue(
                        district, discount, timeToPrereq, standardHorizon, plot, *city);
                    if (cityPlanner->GetDistrictPreference(district) == static_cast<BuildingPreference>(1))
                        info.DistrictPresentValue[index] *= FixedPoint(1.5f);
                }
            } else {
                info.DistrictPresentValue[index] = ValueManager::INVALID_PV;
            }
        }

        info.NeighborCanHaveDistrict = false;
        for (int i = 0; i < 6; ++i) {
            const auto* neighbor = map.GetAdjacentPlot(m_plot, static_cast<DirectionTypes>(i));
            if (!neighbor || info.NeighborCanHaveDistrict) continue;
            const auto neighborDistrict = neighbor->GetCityAttributes().GetDistrictType();
            if (neighborDistrict != static_cast<DistrictTypes>(-1) || neighbor->IsCity() ||
                neighbor->IsImpassable() || neighbor->IsCanyon()) continue;
            if (neighbor->GetFeatureType() == static_cast<FeatureTypes>(-1) || Definitions::GetFeatureDefinitions().At(
                    static_cast<uint32_t>(neighbor->GetFeatureType()))->IsRemovable())
                info.NeighborCanHaveDistrict = true;
        }
    }

    if (plot->IsCity() || plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) ||
        plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1) || plot->IsCanyon()) {
        info.CanBuildImprovement = false;
    } else {
        const auto& mapBuilder = map.GetImprovementBuilder();
        const auto& bonuses = map.GetImprovementYields();
        (void)bonuses;
        const Definition::ImprovementCollection& improvements = Definitions::GetImprovementDefinitions();
        const auto owner = city->GetOwner();
        info.CanBuildImprovement = false;
        for (const auto& improvementDef : improvements) {
            const int index = static_cast<int>(improvementDef->GetCollectionIndex());
            auto improvement = static_cast<ImprovementTypes>(index);
            if (mapBuilder.CanBuildImprovement(improvement, owner, static_cast<UnitTypes>(-1), true) &&
                mapBuilder.CanHaveImprovement(plot, improvement, owner, true)) {
                info.CanBuildImprovement = true;
                int timeToTech = improvementDef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(improvementDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = improvementDef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(improvementDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                const int timeToPrereq = (timeToTech > timeToCivic ? timeToTech : timeToCivic);
                if (timeToPrereq < 0) {
                    info.ImprovementPresentValue[index] = ValueManager::INVALID_PV;
                    continue;
                }
                info.ImprovementPresentValue[index] = ValueManager::NetValue(
                    improvement, discount, timeToPrereq, standardHorizon, plot, *city);
            } else {
                info.ImprovementPresentValue[improvementDef->GetCollectionIndex()] = ValueManager::INVALID_PV;
            }
        }
    }

    if (plot->IsCity() && info.UnitPresentValue) {
        const auto& units = Definitions::GetUnitDefinitions();
        bool canTrainUnits = player.GetMilitaryAI().CanConstructUnits();
        for (const auto& unitDef : units) {
            const auto unit = static_cast<UnitTypes>(static_cast<int>(unitDef->GetCollectionIndex()));
            const auto unitIndex = static_cast<int>(unit);
            if (canTrainUnits && city->GetBuildQueue().CanTrain(
                    unit, true, nullptr, static_cast<MilitaryFormationTypes>(0), true, false)) {
                int timeToTech = unitDef->GetPrereqTechReference()
                    ? 5 + player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(unitDef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int timeToCivic = unitDef->GetPrereqCivicReference()
                    ? 5 + player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(unitDef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                int timeToPrereq = (timeToTech > timeToCivic ? timeToTech : timeToCivic);
                int prereqBuildingTime = 0;
                for (const auto* const& prereqBldgRef : unitDef->GetPrereqBuildingCollection()) {
                    if (!prereqBldgRef) continue;
                    const auto prereqBuilding = static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex()));
                    int buildingDelay = 0;
                    if (!city->GetBuildings().HasBuilding(prereqBuilding)) {
                        int techTurns = prereqBldgRef->GetPrereqTechReference()
                            ? 5 + player.GetResearchAI().EstimatedTurnsToResearch(
                                static_cast<TechTypes>(static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())))
                            : 0;
                        int civicTurns = prereqBldgRef->GetPrereqCivicReference()
                            ? 5 + player.GetCultureAI().EstimatedTimeToResearch(
                                static_cast<CivicTypes>(static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())))
                            : 0;
                        const int prerequisite = (techTurns > civicTurns ? techTurns : civicTurns);
                        const int build = city->GetBuildQueue().GetTurnsLeft(
                            static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())),
                            FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
                        buildingDelay = prerequisite + build;
                        if (curProductionBuilding != static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())))
                            buildingDelay += SWITCH_DELAY;
                    } else {
                        if (city->GetBuildings().GetNumUnitsSupported(prereqBuilding) < 0) {
                            prereqBuildingTime = 0;
                            break;
                        }
                        if (player.GetUnits().GetNumUnitsFromCity(unit, city->GetID()) >=
                                city->GetBuildings().GetNumUnitsSupported(prereqBuilding) ||
                            city->GetBuildings().GetFreeSlot(prereqBuilding) == -1)
                            buildingDelay = -1;
                    }
                    prereqBuildingTime = std::min(prereqBuildingTime, buildingDelay);
                }

                int timeToBuild = timeToPrereq + prereqBuildingTime;
                if (timeToBuild >= 0 && !unitDef->IsMustPurchase()) {
                    const int production = city->GetBuildQueue().GetTurnsLeft(
                        unit, static_cast<MilitaryFormationTypes>(0), FixedPoint(0));
                    timeToBuild += production;
                    if (cityIsProducingSomething && curProductionUnit != unit) timeToBuild += SWITCH_DELAY;
                }
                if (timeToBuild < 0) {
                    info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
                    continue;
                }
                info.UnitPresentValue[unitIndex] = ValueManager::Value(
                    unit, discount, timeToBuild, standardHorizon, player, *city);
            } else {
                info.UnitPresentValue[unitIndex] = ValueManager::INVALID_PV;
            }
        }
    }

    if (plot->IsCity() && info.ProjectPresentValue) {
        const auto& projectModAnalysis = globalAi.GetProjectModifierAnalyzers();
        const auto& projects = Definitions::GetProjectDefinitions();
        for (const auto& projectDef : projects) {
            const int index = static_cast<int>(projectDef->GetCollectionIndex());
            const auto project = static_cast<ProjectTypes>(index);
            bool hasAllPrereqs = false;
            if (!projectDef->GetMaxPlayerInstances().IsValid() ||
                player.GetStats().GetNumProjectsAdvanced(project) < projectDef->GetMaxPlayerInstances().Get()) {
                bool mayContinue = true;
                const auto* const& xpDef = Definitions::GetProject_XP2Definitions().Find(projectDef->GetTypeHash());
                if (projectDef->IsUnlocksFromEffect() || (xpDef && xpDef->IsUnlocksFromEffect()))
                    mayContinue = player.GetSpecialAllowedProject(project);
                if (projectDef->GetMaxPlayerInstances().IsValid()) {
                    int numInstances = 0;
                    for (const auto& otherCity : player.GetCities()) {
                        if (&otherCity != city && otherCity.GetBuildQueue().GetCurrentProductionProject() == project)
                            ++numInstances;
                    }
                    if (numInstances >= projectDef->GetMaxPlayerInstances().Get()) mayContinue = false;
                }
                if (mayContinue &&
                    (!projectDef->GetPrereqCivicReference() || player.GetCulture().HasCivic(static_cast<CivicTypes>(static_cast<int>(projectDef->GetPrereqCivicReference()->GetCollectionIndex())))) &&
                    (!projectDef->GetPrereqTechReference() || player.GetTechs().HasTech(static_cast<TechTypes>(static_cast<int>(projectDef->GetPrereqTechReference()->GetCollectionIndex())))) &&
                    (!projectDef->GetPrereqDistrictReference() || city->GetDistricts().GetNumDistrictsOfType(
                        static_cast<DistrictTypes>(static_cast<int>(projectDef->GetPrereqDistrictReference()->GetCollectionIndex())),
                        true, true) > 0) &&
                    (!projectDef->GetRequiredBuildingReference() || city->GetBuildings().HasBuilding(static_cast<BuildingTypes>(static_cast<int>(projectDef->GetRequiredBuildingReference()->GetCollectionIndex()))))) {
                    bool hasAllProjectPrereqs = true;
                    for (const auto* const& projectPrereq : projectDef->GetPrereqProjectCollectionReference()) {
                        if (projectPrereq && player.GetStats().GetNumProjectsAdvanced(static_cast<ProjectTypes>(static_cast<int>(
                                projectPrereq->GetPrereqProjectReference()->GetCollectionIndex()))) == 0) {
                            hasAllProjectPrereqs = false;
                            break;
                        }
                    }
                    hasAllPrereqs = hasAllProjectPrereqs;
                }
            }
            if (hasAllPrereqs) {
                const int timeToBuild = city->GetBuildQueue().GetTurnsLeft(project, FixedPoint(0));
                info.ProjectPresentValue[index] = ValueManager::Value(
                    project, discount, timeToBuild, standardHorizon, player, *city,
                    &projectModAnalysis[index]);
                if (player.GetGrandStrategicAI().IsProjectFavored(project))
                    info.ProjectPresentValue[index] *= FixedPoint(1.5f);
            } else {
                info.ProjectPresentValue[index] = ValueManager::INVALID_PV;
            }
        }
    }

    if ((!plot->IsCity() && plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1)) ||
        plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1) || plot->IsCanyon()) {
        info.CanPlaceBuilding = false;
        return;
    }
    const auto& builder = map.GetImprovementBuilder();
    const Definition::BuildingCollection& buildings = Definitions::GetBuildingDefinitions();
    info.CanPlaceBuilding = false;
    for (const auto& building : buildings) {
        const int index = static_cast<int>(building->GetCollectionIndex());
        const auto buildingType = static_cast<BuildingTypes>(index);
        if (building->IsIsWonder() && !m_evaluateWonders) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            continue;
        }
        if (!building->IsRequiresPlacement()) {
            info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            if (!(city->GetLocation() == m_plot) || !player.GetCities().CanEverConstruct(buildingType))
                continue;
            Requirements::Results canBuild;
            city->GetBuildQueue().CanConstruct(buildingType, canBuild, false, false, false, false, false);
            if (canBuild.FullFailure) continue;
            int tech = building->GetPrereqTechReference()
                ? player.GetResearchAI().EstimatedTurnsToResearch(
                    static_cast<TechTypes>(static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())))
                : 0;
            int civic = building->GetPrereqCivicReference()
                ? player.GetCultureAI().EstimatedTimeToResearch(
                    static_cast<CivicTypes>(static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())))
                : 0;
            int timeToPrereq = (tech > civic ? tech : civic);
            if (building->GetPrereqDistrictReference() &&
                city->GetDistricts().GetNumDistrictsOfType(static_cast<DistrictTypes>(static_cast<int>(
                    building->GetPrereqDistrictReference()->GetCollectionIndex())), true, true) == 0) {
                timeToPrereq += city->GetBuildQueue().GetTurnsLeft(
                    static_cast<DistrictTypes>(static_cast<int>(building->GetPrereqDistrictReference()->GetCollectionIndex())),
                    static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), nullptr);
                if (city->GetBuildQueue().GetCurrentProductionDistrict() != static_cast<DistrictTypes>(static_cast<int>(
                        building->GetPrereqDistrictReference()->GetCollectionIndex())))
                    timeToPrereq += SWITCH_DELAY;
            }
            const int buildingTurns = city->GetBuildQueue().GetTurnsLeft(
                buildingType, FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
            int timeToBuild = timeToPrereq + buildingTurns;
            if (cityIsProducingSomething &&
                city->GetBuildQueue().GetCurrentProductionBuilding() != buildingType) timeToBuild += SWITCH_DELAY;
            for (const auto* const& prereqBldgRef : building->GetPrereqBuildingCollection()) {
                if (!prereqBldgRef || city->GetBuildings().HasBuilding(
                        static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())))) continue;
                int prereqTech = prereqBldgRef->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(prereqBldgRef->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int prereqCivic = prereqBldgRef->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(prereqBldgRef->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                timeToBuild += (prereqTech > prereqCivic ? prereqTech : prereqCivic);
                timeToBuild += city->GetBuildQueue().GetTurnsLeft(
                    static_cast<BuildingTypes>(static_cast<int>(prereqBldgRef->GetCollectionIndex())),
                    FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
            }
            if (timeToBuild < 0) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            } else {
                info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
                    buildingType, discount, timeToBuild, standardHorizon, player, *city, PlotCoord{});
            }
        } else {
            if (building->GetMaxWorldInstances() > 0 &&
                City::Manager::GetNumBuildings(buildingType) >= building->GetMaxWorldInstances()) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            if (building->GetMaxPlayerInstances() > 0 &&
                player.GetCities().GetNumBuildings(buildingType) >= building->GetMaxPlayerInstances()) {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                continue;
            }
            bool enforceAdjacentDistrict = true;
            int timeToDistrict = 0;
            if (building->GetAdjacentDistrictReference()) {
                enforceAdjacentDistrict = false;
                const auto district = static_cast<DistrictTypes>(static_cast<int>(
                    building->GetAdjacentDistrictReference()->GetCollectionIndex()));
                if (city->GetDistricts().GetNumDistrictsOfType(district, false, true) <= 0) {
                    if (building->GetAdjacentDistrictReference()->IsRequiresPopulation() &&
                        city->GetDistricts().GetNumAllowedDistricts() >=
                            city->GetDistricts().GetNumDistricts(true, false, true, false, false)) {
                        info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                        continue;
                    }
                    timeToDistrict = city->GetBuildQueue().GetTurnsLeft(
                        district, static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1), FixedPoint(0), nullptr);
                    const auto* const& districtDef = districts.At(static_cast<uint32_t>(district));
                    int tech = districtDef->GetPrereqTechReference()
                        ? player.GetResearchAI().EstimatedTurnsToResearch(static_cast<TechTypes>(static_cast<int>(
                            districtDef->GetPrereqTechReference()->GetCollectionIndex())))
                        : 0;
                    int civic = districtDef->GetPrereqCivicReference()
                        ? player.GetCultureAI().EstimatedTimeToResearch(static_cast<CivicTypes>(static_cast<int>(
                            districtDef->GetPrereqCivicReference()->GetCollectionIndex())))
                        : 0;
                    timeToDistrict += (tech > civic ? tech : civic);
                }
            }
            if (builder.CanHaveWonder(plot, buildingType, m_cityId.GetPlayer(), true, true, true,
                    enforceAdjacentDistrict, false, city)) {
                int tech = building->GetPrereqTechReference()
                    ? player.GetResearchAI().EstimatedTurnsToResearch(
                        static_cast<TechTypes>(static_cast<int>(building->GetPrereqTechReference()->GetCollectionIndex())))
                    : 0;
                int civic = building->GetPrereqCivicReference()
                    ? player.GetCultureAI().EstimatedTimeToResearch(
                        static_cast<CivicTypes>(static_cast<int>(building->GetPrereqCivicReference()->GetCollectionIndex())))
                    : 0;
                const int timeToPrereq = timeToDistrict + (tech > civic ? tech : civic);
                const int turns = city->GetBuildQueue().GetTurnsLeft(
                    buildingType, FixedPoint(0), static_cast<FeatureTypes>(-1), static_cast<ResourceTypes>(-1));
                const int timeToBuild = timeToPrereq + turns;
                if (timeToBuild < 0)
                    info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
                else
                    info.BuildingAdjacencyBonuses[index] = ValueManager::NetValue(
                        buildingType, discount, timeToBuild, longHorizon, player, *city, plot->GetLocation());
                info.CanPlaceBuilding = true;
            } else {
                info.BuildingAdjacencyBonuses[index] = ValueManager::INVALID_PV;
            }
        }
    }

    (void)numYields;
}

// Linux XP2 RVA 0x1fd3bf0
void CityEvaluationJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto & evaluation : *m_evaluations) {
            evaluation.Execute(threadId);
        }
        m_isUpdated = true;
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_CityFocus.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetProjectDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/IndexSerializer/Functions.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/UnitRequestContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"

#include <algorithm>
#include <cmath>
#include <utility>

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
extern UnitTypes UNIT_BUILDER;
extern PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_NUMBER;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern YieldTypes YIELD_FAITH;
}

// (conversion instantiation removed)

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd2fb0
void CityBuild::Write(Serialization::OStream& stream) const {
    const uint version = 17;
    stream << version;
    stream << m_pCity->GetComponentID();
    stream << m_cityId;
    Serialization::EnumToStream(stream, m_playerOwner);
    stream << m_cityAiID;
    stream << m_currentYields;
    stream << m_currentBaseYields;
    stream << m_currentGpps;
    stream << m_bestImprovementToMake;
    stream << m_cityThreat;
    stream << m_underAttack;
    stream << m_desiredDefenders;
    stream << m_defendersNeeded;
    stream << m_reservations;
    stream << m_eventTrees;
    stream << m_managedWorkingContract;
    stream << m_managedContracts;
    stream << m_doneOffTurn;
    stream << m_bestPlotToClear;
    stream << m_bestPlotToBuy;
    stream << m_foodLossAmounts;
    stream << m_foodLossTurns;
    stream << m_foodLossPopulations;
    stream << m_cityUnitEfficiencies;
    stream << m_cityTrade;
    stream << m_yieldPreferences;
    stream << m_plotEvaluations;

    const size_t evaluationCount = m_buildingEvaluations.get().size();
    const int buildingCount = static_cast<int>(Definitions::GetBuildingDefinitions().GetCount());
    const int numPlots = static_cast<int>(evaluationCount / (buildingCount >= 1 ? buildingCount : 1));
    stream << numPlots;
    for (int i = 0; i < numPlots; ++i) {
        Serialization::WriteIndexHashArray(stream,
            &m_buildingEvaluations.get().at(i * Definitions::GetBuildingDefinitions().GetCount()),
            Definitions::GetBuildingDefinitions());
        Serialization::WriteIndexHashArray(stream,
            &m_districtEvaluations.get().at(i * Definitions::GetDistrictDefinitions().GetCount()),
            Definitions::GetDistrictDefinitions());
        Serialization::WriteIndexHashArray(stream,
            &m_improvementEvaluations.get().at(i * Definitions::GetImprovementDefinitions().GetCount()),
            Definitions::GetImprovementDefinitions());
    }
    Serialization::WriteIndexHashArray(stream, m_unitEvaluations.get().data(),
                                       Definitions::GetUnitDefinitions());
    Serialization::WriteIndexHashArray(stream, m_cachedUnitEvaluations.get().data(),
                                       Definitions::GetUnitDefinitions());
    Serialization::WriteIndexHashArray(stream, m_projectEvaluations.get().data(),
                                       Definitions::GetProjectDefinitions());
    stream << m_powerSurplus;
    stream << m_defaultBuildPresentValue;
    Serialization::WriteIndexHashArray(stream, m_unimprovedResources.get().data(),
                                       Definitions::GetResourceDefinitions());
}

// Linux XP2 RVA 0x1fd74c0
void CityBuild::Initialize(GameCore::City::Instance* pCity, bool bIsPreUnserialize) {
    m_doneOffTurn = false;
    m_pCity = pCity;
    m_cityId = m_pCity->GetID();
    m_playerOwner = m_pCity->GetOwner();
    m_cityTrade.edit().Initialize(pCity);
    InitializeArchive();
    m_cityThreat = GameCore::AI::Control::ControlPriority(-1);
    m_underAttack = false;
    m_desiredDefenders = 0;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    m_numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    m_numBuildings = Definitions::GetBuildingDefinitions().GetCount();
    m_numImprovements = Definitions::GetImprovementDefinitions().GetCount();
    m_eventTrees.edit().assign(6, GameCore::INVALID_ID);

    int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    m_currentGpps.edit().Reset(GameCore::FixedPoint(0));
    m_currentYields.edit().Reset(GameCore::FixedPoint(0));
    m_currentBaseYields.edit().Reset(GameCore::FixedPoint(0));
    m_plotEvaluations.resize(numPlots);
    m_districtEvaluations.edit().assign(m_numDistricts.get() * numPlots, GameCore::FixedPoint(0));
    m_buildingEvaluations.edit().assign(m_numBuildings.get() * numPlots, GameCore::FixedPoint(0));
    m_improvementEvaluations.edit().assign(m_numImprovements.get() * numPlots, GameCore::FixedPoint(0));
    m_unitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_cachedUnitEvaluations.edit().assign(Definitions::GetUnitDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_projectEvaluations.edit().assign(Definitions::GetProjectDefinitions().GetCount(), GameCore::FixedPoint(0));
    m_reservations.edit().assign(numPlots, CityPlotReservationInfo());
    m_unimprovedResources.edit().assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    m_powerSurplus = GameCore::FixedPoint(0);
    m_defaultBuildPresentValue = GameCore::FixedPoint(0);

    if (m_pCity->GetLocation().IsValid()) InitializePlotAnalyzers();

    m_threadedEvaluator.Initialize(m_plotEvaluations);
    m_cityPlanner = &player.GetGrandStrategicAI().GetCityPlanner();

    m_receivedContractSignal = player.GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &CityBuild::ReceiveContract));
    m_districtStartedSignal = player.GetSignals().OnStartDistrictConstruction.Subscribe(
        Message::Slot(this, &CityBuild::ReconsiderDistrictConstruction));

    GameCore::Game::Signals& gameSignals = Context::Globals::GetGame()->GetSignals();
    m_buildingStartedSignal = gameSignals.OnWonderStarted.Subscribe(
        Message::Slot(this, &CityBuild::ReconsiderWonderConstruction));
    m_tradeRouteStartedCallback = gameSignals.OnTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x1fe1040
        [this](const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
            m_cityTrade.edit().StartTradeRouteFrom(origin, destination);
        });
    m_tradeRouteEndedCallback = gameSignals.OnTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x1fe1190
        [this](GameCore::Player::Instance* fromPlayer, GameCore::Player::Instance* toPlayer,
               GameCore::Player::CityID origin, GameCore::Player::CityID, bool) {
            m_cityTrade.edit().EndTradeRouteFrom(fromPlayer, toPlayer, origin);
        });

    if (!bIsPreUnserialize) InitializeLists();
}

// Linux XP2 RVA 0x1fe0940
GameCore::FixedPoint CityBuild::BestExpectedYieldFor(GameCore::BuildingTypes building) const {
    if (m_plotEvaluations.size() <= 0) return ValueManager::INVALID_PV;
    const GameCore::AI::CityPlotInfo& evaluation = m_plotEvaluations[0].GetEvaluation();
    return evaluation.BuildingAdjacencyBonuses[static_cast<int>(building)];
}

// Linux XP2 RVA 0x1fdf810
GameCore::PlotCoord CityBuild::GetReservedPlot(GameCore::IDType controller, uint tag) const {
    GameCore::PlotCoord reservedLocation;
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        if (eval.GetEvaluation().Reservation &&
            eval.GetEvaluation().Reservation->Controller == controller &&
            (!tag || eval.GetEvaluation().Reservation->Tag == tag)) {
            reservedLocation = eval.GetEvaluation().Location;
        }
    }
    return reservedLocation;
}

// Linux XP2 RVA 0x1fde4e0
bool CityBuild::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (m_priority == priority) {
        const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
        if (queue.Front()) {
            if (static_cast<int>(m_cityThreat.get()) == -1) return true;
        }
        QueueNextBuild();
        if (static_cast<int>(m_cityThreat.get()) == -1) return true;

        {
            GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
            GameCore::UnitTypes bestUnit = GetBestUnitToBuild(GameCore::DomainTypes(-1));
            if (!player.IsHuman()) {
                while (bestUnit != GameCore::UnitTypes(-1) &&
                       player.GetEconomicAI().TryPurchaseUnit(
                           m_pCity, bestUnit, GameCore::MilitaryFormationTypes(0))) {
                    bestUnit = GetBestUnitToBuild(GameCore::DomainTypes(-1));
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x1fdc450
GameCore::DistrictTypes CityBuild::GetBestDistrict(GameCore::PlotCoord& location) const {
    int numDistricts = Definitions::GetDistrictDefinitions().GetCount();
    GameCore::FixedPoint bestPresentValue = ValueManager::INVALID_PV;
    GameCore::DistrictTypes bestDistrict = GameCore::DistrictTypes(-1);
    for (const GameCore::AI::CityPlotEvaluation& plotEval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& eval = plotEval.GetEvaluation();
        if (!eval.CanBuildDistrict || (!eval.Owned && !eval.CanPurchase)) continue;
        GameCore::FixedPoint reservationValue = IsValidReservation(*eval.Reservation)
            ? eval.Reservation->Value : ValueManager::INVALID_PV;
        for (int i = 0; i < numDistricts; ++i) {
            if (eval.DistrictPresentValue[i] > reservationValue &&
                eval.DistrictPresentValue[i] >= bestPresentValue) {
                if (bestPresentValue == eval.DistrictPresentValue[i] &&
                    !Context::Globals::GetGame()->GetRandNum(2, "City Build District Choice")) continue;
                bestPresentValue = eval.DistrictPresentValue[i];
                location = eval.Location;
                bestDistrict = GameCore::DistrictTypes(i);
            }
        }
    }
    return bestDistrict;
}

// Linux XP2 RVA 0x1fde8c0
const GameCore::Map::Plot::Instance* CityBuild::GetBestLocationFor(
        GameCore::DistrictTypes district, bool mustBeClear) const {
    if (m_pCity->GetDistricts().GetNumDistrictsOfType(district, false, true) > 0) {
        const GameCore::District::Instance* existingDistrict =
            m_pCity->GetDistricts().GetDistrict(district, false);
        if (existingDistrict && existingDistrict->IsPillaged()) return existingDistrict->GetPlot();
        return nullptr;
    }

    const int numHexes = GameCore::City::CityHexspace::GetNumPlots();
    (void)numHexes;
    GameCore::PlotCoord bestHexIndex;
    GameCore::FixedPoint bestAdjacencyBonus(0);
    bool bestSpotIsAlreadyClear = true;
    bool bestSpotIsOwned = false;
    const int districtIndex = static_cast<int>(district);
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& curEval = eval.GetEvaluation();
        if (!curEval.Location.IsValid() || !curEval.Reservation ||
            IsValidReservation(*curEval.Reservation) ||
            (!curEval.Owned && !curEval.CanPurchase) || !curEval.CanBuildDistrict) continue;
        if (!(curEval.DistrictPresentValue[districtIndex] > ValueManager::INVALID_PV)) continue;
        if (bestHexIndex.IsValid() &&
            !(curEval.DistrictPresentValue[districtIndex] > bestAdjacencyBonus)) continue;

        bestHexIndex = curEval.Location;
        bestSpotIsAlreadyClear = curEval.Feature == GameCore::FeatureTypes(-1);
        bestAdjacencyBonus = curEval.DistrictPresentValue[districtIndex];
        bestSpotIsOwned = curEval.Owned;
    }
    if (!bestHexIndex.IsValid()) return nullptr;
    if (mustBeClear && !bestSpotIsAlreadyClear && !bestSpotIsOwned) return nullptr;
    return Context::Globals::GetMap()->GetPlot(bestHexIndex);
}

// Linux XP2 RVA 0x1fdee50
bool CityBuild::BuildDistrict(GameCore::DistrictTypes district,
                              GameCore::FixedPoint presentValue, GameCore::PlotCoord location) {
    if (district == GameCore::DistrictTypes(-1)) {
        const auto* definition = Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned>(district));
        if (definition->IsOnePerCity()) {
            if (m_pCity->GetDistricts().GetNumDistrictsOfType(district, false, true)) {
                if (!m_pCity->GetDistricts().GetDistrictAt(location)) return false;
                if (m_pCity->GetDistricts().GetDistrictAt(location)->GetType() != district) return false;
                if (m_pCity->GetDistricts().GetDistrictAt(location)->IsComplete() &&
                    !m_pCity->GetDistricts().AreAllPillaged(district)) return false;
            }
        }
    }
    if (!location.IsValid()) {
        if (const GameCore::Map::Plot::Instance* best = GetBestLocationFor(district, true))
            location = best->GetLocation();
    }
    const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
    if (!location.IsValid() || !queue.CanZone(district, false, location, nullptr)) return false;

    GameCore::City::Operations::Request request;
    GameCore::City::Operations::Build::MakeRequest(district, location, &request);
    if (!GameCore::City::Operations::Manager::Get().CanStart(m_pCity, request, false, nullptr)) return false;
    GameCore::City::Operations::Manager::Edit().Add(
        m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
    m_defaultBuildPresentValue = presentValue;
    return true;
}

// Linux XP2 RVA 0x1fde5f0
const GameCore::Map::Plot::Instance* CityBuild::GetBestLocationFor(
        GameCore::BuildingTypes building, GameCore::PlotCoord* districtLocation,
        GameCore::FixedPoint* currentValue) const {
    const auto buildingDef = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (!buildingDef->IsRequiresPlacement()) return nullptr;
    GameCore::DistrictTypes requiredDistrict = GameCore::DistrictTypes(-1);
    if (buildingDef->GetAdjacentDistrictReference()) {
        requiredDistrict = GameCore::DistrictTypes(
            buildingDef->GetAdjacentDistrictReference()->GetCollectionIndex());
    }
    const bool districtPositionNeeded = requiredDistrict != GameCore::DistrictTypes(-1) &&
        !m_pCity->GetDistricts().GetNumDistrictsOfType(requiredDistrict, false, true);
    GameCore::FixedPoint bestBonus(0);
    GameCore::PlotCoord bestHex;
    GameCore::PlotCoord districtPos;
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& plotEval = eval.GetEvaluation();
        if (!plotEval.Location.IsValid() || IsValidReservation(*plotEval.Reservation) ||
            !plotEval.Owned || !plotEval.CanPlaceBuilding) continue;
        const GameCore::FixedPoint curBonus = plotEval.BuildingAdjacencyBonuses[static_cast<int>(building)];
        if (!(curBonus > ValueManager::INVALID_PV) ||
            (bestHex.IsValid() && !(curBonus > bestBonus))) continue;

        if (!districtPositionNeeded) {
            bestHex = plotEval.Location;
            bestBonus = curBonus;
        } else {
            for (int dir = 0; dir < 6; ++dir) {
                const int neighborIndex = plotEval.Neighbors[dir];
                if (neighborIndex < 0) continue;
                const GameCore::AI::CityPlotInfo& neighbor =
                    m_plotEvaluations[neighborIndex].GetEvaluation();
                if (neighbor.CanBuildDistrict &&
                    neighbor.DistrictPresentValue[static_cast<int>(requiredDistrict)] > ValueManager::INVALID_PV) {
                    bestHex = plotEval.Location;
                    bestBonus = curBonus;
                    districtPos = neighbor.Location;
                    break;
                }
            }
        }
    }
    if (!bestHex.IsValid()) return nullptr;
    if (districtPositionNeeded && districtLocation) *districtLocation = districtPos;
    if (currentValue) *currentValue = bestBonus;
    return Context::Globals::GetMap()->GetPlot(bestHex);
}

// Linux XP2 RVA 0x1fd9590
void CityBuild::QueueNextBuild() {
    const GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    if (!owner.IsHuman()) {
        GameCore::City::BuildQueue& kQueue = m_pCity->EditBuildQueue();
        if (kQueue.Front()) return;
        GameCore::AI::Control::Manager& controlManager =
            Context::Globals::GetPlayer(m_pCity->GetOwner()).GetAiControlManager();
        (void)controlManager;
        m_managedWorkingContract.edit().Release();
        GameCore::Interfaces::ILogFile1* log =
            Context::Globals::GetLogging()->GetLogFile(AI_CITY_BUILD_LOGGING);

        for (GameCore::AI::Control::Handle& contract : m_managedContracts.edit()) {
            if (contract == nullptr || contract->GetProgress() !=
                GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED ||
                !contract->Validate(*this)) {
                if (contract != nullptr && log) contract->LogContract(log, *this);
                contract.Release();
                continue;
            }
            contract->Update(*this);
            if (m_managedWorkingContract.get() == nullptr ||
                contract->GetPresentValue() > m_managedWorkingContract.get()->GetPresentValue()) {
                m_managedWorkingContract = contract;
            }
        }
        m_managedContracts.edit().erase(
            std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
            m_managedContracts.edit().end());

        GameCore::City::Operations::Request request;
        GameCore::FixedPoint bestBuildingValue(0);
        GameCore::FixedPoint bestProjectValue(0);
        GameCore::FixedPoint bestUnitValue(0);
        GameCore::BuildingTypes bestBuilding = static_cast<GameCore::BuildingTypes>(-1);
        GameCore::ProjectTypes bestProject = static_cast<GameCore::ProjectTypes>(-1);
        GameCore::UnitTypes bestUnit = static_cast<GameCore::UnitTypes>(-1);
        if (!(owner.GetMilitaryAI().IsOnWarFooting() ||
              (IsUnderThreat() && (m_pCity->GetDistrict().GetDamage(
                  GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) != 0 || m_underAttack.get())))) {
            bestBuilding = GetBestBuilding(bestBuildingValue, true, false);
            bestProject = GetBestProject(bestProjectValue);
            bestUnit = GetBestUnit(bestUnitValue, true, false);
        } else {
            bestBuilding = GetBestBuilding(bestBuildingValue, true, true);
            bestUnit = GetBestUnit(bestUnitValue, true, true);
        }
        if (m_managedWorkingContract.get() != nullptr &&
            m_managedWorkingContract.get()->GetPresentValue() >= bestUnitValue - GameCore::FixedPoint(1) &&
            m_managedWorkingContract.get()->GetPresentValue() >= bestProjectValue) {
            if (m_managedWorkingContract.edit()->Execute(*this)) return;
            m_managedWorkingContract.edit().Release();
        } else {
            m_managedWorkingContract.edit().Release();
        }
        const char* cityName = m_pCity->GetName();

        if (bestBuilding != GameCore::BuildingTypes(-1) &&
            bestBuildingValue >= bestUnitValue && bestBuildingValue >= bestProjectValue) {
            if (BuildBuilding(bestBuilding, bestBuildingValue, GameCore::PlotCoord())) {
                if (log) {
                    log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                        Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
                        Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(bestBuilding))->GetBuildingType(),
                        "Default Specialization", bestBuildingValue.AsFloat());
                }
                return;
            }
        } else if (bestUnit != GameCore::UnitTypes(-1) && bestUnitValue >= bestProjectValue) {
            if (BuildUnit(bestUnit, bestUnitValue)) {
                if (log) {
                    log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                        Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
                        Definitions::GetUnitDefinitions().At(static_cast<unsigned>(bestUnit))->GetUnitType(),
                        "Default Specialization", bestUnitValue.AsFloat());
                }
                return;
            }
        } else if (bestProject != GameCore::ProjectTypes(-1) && BuildProject(bestProject, bestProjectValue)) {
            if (log) {
                log->Message("%d, %d, %s, , , %s, %s, , , Value %3.1f",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
                    Definitions::GetProjectDefinitions().At(static_cast<unsigned>(bestProject))->GetProjectType(),
                        "Default Specialization", bestProjectValue.AsFloat());
            }
            return;
        }

        GameCore::UnitTypes bestUnitFallback = GetBestUnitToBuild(GameCore::DomainTypes(-1));
        if (bestUnitFallback != GameCore::UnitTypes(-1) && owner.IsMajor()) {
            GameCore::MilitaryFormationTypes bestFormation = m_pCity->GetBuildQueue().GetBestFormationFor(bestUnitFallback);
            GameCore::City::Operations::Build::MakeRequest(bestUnitFallback, bestFormation, &request);
            GameCore::City::Operations::Manager::Edit().Add(
                m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
            if (log) {
                log->Message("%d, %d, %s, , , %s, %s",
                    Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
                    Definitions::GetUnitDefinitions().At(static_cast<unsigned>(
                        GameCore::City::Operations::Build::GetParameters(request)->GetUnitType()))->GetUnitType(),
                    "Generic Offense");
            }
        } else if (log) {
            log->Message("%d, %d, %s, , , %s, %s",
                Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
                "NO BUILDS AT ALL (maybe city was nuked?)", "Generic Offense");
        }
    }
}

// Linux XP2 RVA 0x1fd81c0
void CityBuild::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& player = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetCityEventHandler();
    handler.ExecuteAgendaQuery(m_eventHandles.edit(), agenda, player.GetHandicap());
}

// Linux XP2 RVA 0x1fe08f0
void CityBuild::AssignDefender(GameCore::Unit::Instance * defender) {
    defender->SetAiController(UINT32_MAX);
    defender->SetAIType(UnitAITypes::UNITAI_DEFENDER);
    defender->SetBarbarianTribeIndex(int(m_pCity->GetID()));
}

// Linux XP2 RVA 0x1fded80
int CityBuild::NumUnimprovedResources(GameCore::ResourceTypes resource) const {
    return m_unimprovedResources.get()[static_cast<size_t>(static_cast<int>(resource))];
}

// Linux XP2 RVA 0x1fd7ec0
void CityBuild::ReconsiderDistrictConstruction(GameCore::DistrictTypes district) {
    for (GameCore::AI::Control::Handle& handle : m_managedContracts.edit()) {
        GameCore::AI::Control::UnitRequestContract* unitContract =
            handle.As<GameCore::AI::Control::UnitRequestContract>();
        if (unitContract && unitContract->GetDistrict() == district &&
            unitContract->GetProgress() !=
                GameCore::AI::Control::Contract::ContractProgress::CP_IN_PROGRESS) {
            unitContract->CancelContract();
            handle.Release();
        }
    }
}

// Linux XP2 RVA 0x1fdf190
bool CityBuild::GetNextFoodBoundary(int startTurn, int& nextBoundary, int& population,
                                    GameCore::FixedPoint& foodLoss) const {
    const GameCore::FixedPoint* foodLossIterator = m_foodLossAmounts.get().begin();
    const int* foodPopIterator = m_foodLossPopulations.get().begin();
    for (const int& turn : m_foodLossTurns.get()) {
        if (turn > startTurn) {
            foodLoss = *foodLossIterator;
            nextBoundary = turn;
            population = *foodPopIterator;
            return true;
        }
        ++foodLossIterator;
        ++foodPopIterator;
    }
    return false;
}

// Linux XP2 RVA 0x1fd7f60
void CityBuild::ReconsiderWonderConstruction(GameCore::City::Instance* source,
                                              GameCore::BuildingTypes building) {
    const GameCore::Definition::Building* definition =
        Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (!definition->IsIsWonder() || source == m_pCity ||
        source->GetOwner() != m_pCity->GetOwner()) return;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    GameCore::AI::BehaviorTree::Manager& treeManager = player.GetBehaviorTreeManager();
    for (GameCore::AI::Control::Handle& contract : m_managedContracts.edit()) {
        (void)contract;
        GameCore::AI::BehaviorTree::BehaviorTree* tree =
            treeManager.FindById(m_eventTrees.get().at(4));
        if (tree && tree->GetTrigger().Building == building) tree->MarkForDestroy();
    }
}

// Linux XP2 RVA 0x1fd80b0
void CityBuild::InitializeLists() {
    GameCore::Player::Instance& player = Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    if (GlobalAi::HasAiPersonality(&player)) {
        GameCore::AI::Lists::Handler<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>,
                                                       ::String::ASCII>>& eventQuery =
            Context::Globals::GetGame()->GetGlobalAi().GetCityEventHandler();
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(&player);
        if (type != GameCore::LeaderTypes(-1)) {
            const GameCore::Definition::Leader* leader =
                Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(type));
            const char* leaderName = leader->GetLeaderType();
            eventQuery.ExecuteLeaderQuery(m_eventHandles.edit(), leaderName,
                                          player.GetCivilizationType(), player.GetHandicap());
        }
    }

    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    m_yields[0].assign(numYields, 0);
    m_yields[1].assign(numYields, 0);
}

// Linux XP2 RVA 0x1fd7bc0
void CityBuild::InitializePlotAnalyzers() {
    int fullRing = GameCore::City::CityHexspace::GetNumPlots();
    const GameCore::Player::Instance& player =
        Context::Globals::GetPlayer(m_pCity->GetOwner());
    const GameCore::CivilizationLevelTypes civLevel = player.GetLevel();
    const GameCore::Definition::CivilizationLevel* const& civLevelInfo =
        Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint32_t>(civLevel));
    if (!civLevelInfo) return;
    int dataIndex = 0;
    for (int i = 0; i < fullRing; ++i) {
        const GameCore::Map::Plot::Instance* plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity, i);
        if (plot) {
            m_plotEvaluations[dataIndex].Initialize(m_pCity, i, dataIndex,
                m_districtEvaluations.edit().data(),
                m_buildingEvaluations.edit().data(),
                m_improvementEvaluations.edit().data(),
                m_unitEvaluations.edit().data(),
                m_projectEvaluations.edit().data(),
                m_reservations.edit().data());
            ++dataIndex;
        }
    }
    for (GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations)
        eval.FindNeighbors(m_plotEvaluations);
}

// Linux XP2 RVA 0x1fd8a70
GameCore::FixedPoint CityBuild::YieldAdvantage(GameCore::YieldTypes yield,
                                               bool fullPotential) const {
    const GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    const int yieldIndex = static_cast<int>(yield);
    const int numHexes = fullPotential ? GameCore::City::CityHexspace::GetNumPlots() : 6;
    const GameCore::FixedPoint hexError(fullPotential ? 6.083f : 2.449f);
    GameCore::FixedPoint averageYield =
        globalAi.GetAverageYield(yield) * GameCore::FixedPoint(numHexes);
    GameCore::FixedPoint averageError =
        globalAi.GetAverageYieldError(yield) * hexError;

    const GameCore::Player::Instance& player =
        Context::Globals::GetPlayer(m_pCity->GetOwner());
    const GameCore::AI::CivKnowledge& knowledge = player.GetTargets().GetKnowledgeBase();
    if (knowledge.NumKnownCities() >= globalAi.GetNumStartingCities()) {
        averageYield = knowledge.GetAverageYield(yield);
        averageError = knowledge.GetYieldError(yield);
    }

    GameCore::FixedPoint myYield = m_pCity->GetYield(yield) > m_yields[fullPotential][yieldIndex]
        ? m_pCity->GetYield(yield) : m_yields[fullPotential][yieldIndex];
    return averageError > GameCore::FixedPoint(0.0f)
        ? (myYield - averageYield) / averageError : myYield - averageYield;
}

// Linux XP2 RVA 0x1fddef0
void CityBuild::AnalyzeCityPlots() {
    m_bestPlotToBuy.edit().SetInvalid();
    std::fill(m_unimprovedResources.edit().begin(), m_unimprovedResources.edit().end(), 0);
    GameCore::FixedPoint bestAdjacency(0);
    uint numPlots = GameCore::City::CityHexspace::GetNumPlots();
    (void)numPlots;
    const GameCore::AI::CityPlotInfo* bestEval = nullptr;
    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& plotEval = eval.GetEvaluation();
        if (plotEval.Owned && plotEval.Resource != GameCore::ResourceTypes(-1) &&
            !plotEval.HasImprovement) {
            ++m_unimprovedResources.edit()[
                static_cast<size_t>(static_cast<int>(plotEval.Resource))];
        }
        if (!plotEval.CanPurchase || plotEval.Resource == GameCore::ResourceTypes(-1)) continue;
        if (!bestEval) {
            bestEval = &plotEval;
            continue;
        }
        if (bestEval->Resource == GameCore::ResourceTypes(-1) ||
            (bestEval->Feature != GameCore::FeatureTypes(-1) &&
             plotEval.Feature == GameCore::FeatureTypes(-1))) {
            bestAdjacency = plotEval.ImprovementPresentValue[0];
            for (uint j = 1; j < m_numImprovements.get(); ++j) {
                if (plotEval.ImprovementPresentValue[j] > bestAdjacency) {
                    bestAdjacency = plotEval.ImprovementPresentValue[j];
                }
            }
            bestEval = &plotEval;
            continue;
        }
        for (uint j = 0; j < m_numImprovements.get(); ++j) {
            if (plotEval.ImprovementPresentValue[j] > bestAdjacency) {
                bestAdjacency = plotEval.ImprovementPresentValue[j];
                bestEval = &plotEval;
            }
        }
    }
    if (bestEval) m_bestPlotToBuy = bestEval->Location;
}

// Linux XP2 RVA 0x1fdf2d0
GameCore::ImprovementTypes CityBuild::GetBestImprovementFor(
    const GameCore::PlotCoord& plot, const GameCore::Unit::Instance* builder,
    bool canBuildNow) const {
    GameCore::ImprovementTypes bestImprovement = static_cast<GameCore::ImprovementTypes>(-1);
    GameCore::UnitTypes builderType = static_cast<GameCore::UnitTypes>(-1);
    if (builder) builderType = builder->GetType();

    for (const GameCore::AI::CityPlotEvaluation& eval : m_plotEvaluations) {
        if (eval.GetEvaluation().Location == plot) {
            const GameCore::AI::CityPlotInfo& plotEval = eval.GetEvaluation();
            const uint numImprovements = Definitions::GetImprovementDefinitions().GetCount();
            if (canBuildNow) {
                GameCore::FixedPoint bestCurrentScore(0);
                const GameCore::Map::Improvement::Builder& improvementBuilder =
                    Context::Globals::GetMap()->GetImprovementBuilder();
                const GameCore::Map::Plot::Instance* const mapPlot =
                    Context::Globals::GetMap()->GetPlot(plot);
                const GameCore::PlayerTypes owner = m_pCity->GetOwner();
                for (uint i = 0; i < numImprovements; ++i) {
                    if (plotEval.ImprovementPresentValue[i] > bestCurrentScore &&
                        improvementBuilder.CanBuildImprovement(GameCore::ImprovementTypes(i), owner,
                                                                builderType, true) &&
                        improvementBuilder.CanHaveImprovement(mapPlot, GameCore::ImprovementTypes(i),
                                                              owner, false)) {
                        bestCurrentScore = plotEval.ImprovementPresentValue[i];
                        bestImprovement = GameCore::ImprovementTypes(i);
                    }
                }
            } else {
                auto* const bestImprovementIt = std::max_element(plotEval.ImprovementPresentValue,
                    plotEval.ImprovementPresentValue + numImprovements);
                if (bestImprovementIt != plotEval.ImprovementPresentValue + numImprovements) {
                    bestImprovement = GameCore::ImprovementTypes(
                        static_cast<int>(std::distance(plotEval.ImprovementPresentValue, bestImprovementIt)));
                }
            }
        }
    }
    return bestImprovement;
}

// Linux XP2 RVA 0x1fd8e00
void CityBuild::AnalyzeTerrain() {
    int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    (void)numPlots;
    const GameCore::Player::Instance& player =
        Context::Globals::GetPlayer(m_pCity->GetOwner());
    m_bestPlotToClear = GameCore::PlotCoord();
    m_bestImprovementToMake = GameCore::ImprovementTypes(-1);
    const GameCore::Map::Improvement::Builder& improvementBuilder =
        Context::Globals::GetMap()->GetImprovementBuilder();
    (void)improvementBuilder;
    const auto& improvements = Definitions::GetImprovementDefinitions();
    (void)improvements;
    bool hasTechForImprovement = false;
    GameCore::FixedPoint bestPresentValue = ValueManager::INVALID_PV;
    for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        if (!evaluation.GetEvaluation().Owned) continue;
        GameCore::ImprovementTypes curImprovement = static_cast<GameCore::ImprovementTypes>(-1);
        bool plotIsCleared = false;
        GameCore::FixedPoint curValue =
            evaluation.BestNetPresentValue(0, curImprovement, plotIsCleared);
        if (IsValidReservation(*evaluation.GetEvaluation().Reservation) ||
            !(curValue > bestPresentValue ||
              (!hasTechForImprovement && curImprovement != GameCore::ImprovementTypes(-1)))) continue;

        if (curImprovement != GameCore::ImprovementTypes(-1)) {
            const bool hasTech = player.GetTechs().HasTechFor(curImprovement);
            const bool hasCulture = player.GetCulture().HasCivicsFor(curImprovement);
            if (hasTechForImprovement && !(hasTech && hasCulture)) continue;
            if (!improvementBuilder.CanBuildImprovement(curImprovement, player.GetID(),
                                                        GameCore::UNIT_BUILDER, false)) continue;
            hasTechForImprovement = hasTech && hasCulture;
        }
        bestPresentValue = curValue;
        m_bestImprovementToMake = curImprovement;
        if (plotIsCleared || curImprovement != GameCore::ImprovementTypes(-1))
            m_bestPlotToClear = evaluation.GetEvaluation().Location;
    }
}

// Linux XP2 RVA 0x1fde140
void CityBuild::CalculateFoodCurve() {
    m_foodLossTurns.edit().clear();
    m_foodLossAmounts.edit().clear();
    m_foodLossPopulations.edit().clear();

    const GameCore::City::Growth& cityGrowth = m_pCity->GetGrowth();
    GameCore::FixedPoint baseSurplus = cityGrowth.GetFoodSurplus();
    GameCore::FixedPoint curSurplusReduction = cityGrowth.GetHousingGrowthModifier();
    if (curSurplusReduction != GameCore::FixedPoint(1)) {
        m_foodLossTurns.edit().emplace_back() = 0;
        m_foodLossAmounts.edit().emplace_back() =
            (-baseSurplus) * (curSurplusReduction - GameCore::FixedPoint(1));
        m_foodLossPopulations.edit().emplace_back() = m_pCity->GetPopulation();
    }

    int curTurn = cityGrowth.GetTurnsUntilGrowth();
    int curHousing = cityGrowth.GetHousing();
    int curPop = m_pCity->GetPopulation() + 1;
    while (curTurn < m_foodProjectionHorizon.get()) {
        if (Rules::Economic::Get().GetHousingSurplusReduction(curHousing - curPop) !=
            curSurplusReduction) {
            curSurplusReduction =
                Rules::Economic::Get().GetHousingSurplusReduction(curHousing - curPop);
            m_foodLossTurns.edit().emplace_back() = curTurn;
            m_foodLossAmounts.edit().emplace_back() =
                (-baseSurplus) * (curSurplusReduction - GameCore::FixedPoint(1));
            m_foodLossPopulations.edit().emplace_back() = curPop;
        }

        GameCore::FixedPoint foodNeeded(
            Rules::Economic::Get().GetGrowthThreshold(curPop));
        if (curSurplusReduction * baseSurplus > GameCore::FixedPoint(0)) {
            curTurn += (foodNeeded / (curSurplusReduction * baseSurplus)).AsInt();
            baseSurplus = std::max(baseSurplus - GameCore::FixedPoint(2),
                GameCore::FixedPoint(0));
        } else {
            break;
        }
        ++curPop;
    }
}

// Linux XP2 RVA 0x1fda700
GameCore::UnitTypes CityBuild::GetBestUnitToBuild(GameCore::DomainTypes domain) const {
    GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1> bestTypes;
    bestTypes.reserve(static_cast<uint>(m_cityUnitEfficiencies.size()));
    GameCore::FixedPoint bestOverallEfficiency(0);
    GameCore::FixedPoint bestEnemyEfficiency(0);
    for (const GameCore::AI::UnitEfficiencyInfo& unitInfo : m_cityUnitEfficiencies) {
        if (!unitInfo.CanBuild || !m_pCity->GetBuildQueue().CanTrain(
                unitInfo.UnitType, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false) ||
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType))->IsMustPurchase())
            continue;
        if (domain != GameCore::DomainTypes(-1)) {
            const auto& unitDef =
                Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType));
            if (GameCore::Definition::Utility::NameToDomainType(unitDef->GetDomainHash()) != domain)
                continue;
        }
        if (!(unitInfo.EfficiencyAgainstEveryone >= bestOverallEfficiency) ||
            !(unitInfo.EfficiencyAgainstAllEnemies >= bestEnemyEfficiency))
            break;
        bestTypes.push_back(unitInfo.UnitType, 1);
        bestOverallEfficiency = unitInfo.EfficiencyAgainstEveryone;
        bestEnemyEfficiency = unitInfo.EfficiencyAgainstAllEnemies;
    }
    if (bestTypes.size() == 1) return bestTypes.GetElement(0);
    if (bestTypes.size() >= 2) return bestTypes.GetElement(0);
    return GameCore::UnitTypes(-1);
}

// Linux XP2 RVA 0x1fd5c70
CityBuild::CityBuild()
    : m_syncArchive(*this, AutoVariableString("AI::CityBuild"), AutoVariable::GetSyncManager()),
      m_cityId(AutoVariableString("m_cityId"), m_syncArchive, GameCore::INVALID_ID, false),
      m_playerOwner(AutoVariableString("m_playerOwner"), m_syncArchive,
                    GameCore::PlayerTypes(-1), false),
      m_cityThreat(AutoVariableString("m_cityThreat"), m_syncArchive,
                   GameCore::AI::Control::ControlPriority(-1), false),
      m_underAttack(AutoVariableString("m_underAttack"), m_syncArchive, false, false),
      m_desiredDefenders(AutoVariableString("m_desiredDefenders"), m_syncArchive, 0, false),
      m_defendersNeeded(AutoVariableString("m_defendersNeeded"), m_syncArchive, 0, false),
      m_cityAiID(AutoVariableString("m_cityAiID"), m_syncArchive, GameCore::INVALID_ID, false),
      m_managedWorkingContract(AutoVariableString("m_managedWorkingContract"), m_syncArchive),
      m_managedContracts(AutoVariableString("m_managedContracts"), m_syncArchive),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 GameCore::AI::Control::ControlPriority(2), false),
      m_doneOffTurn(AutoVariableString("m_doneOffTurn"), m_syncArchive, false, false),
      m_cityPlanner(nullptr),
      m_bestPlotToClear(AutoVariableString("m_bestPlotToClear"), m_syncArchive),
      m_bestPlotToBuy(AutoVariableString("m_bestPlotToBuy"), m_syncArchive),
      m_bestImprovementToMake(AutoVariableString("m_bestImprovementToMake"), m_syncArchive,
                              GameCore::ImprovementTypes(-1), false),
      m_cityUnitEfficiencies(),
      m_foodProjectionHorizon(AutoVariableString("m_foodProjectionHorizon"), m_syncArchive,
                              100, false),
      m_foodLossTurns(AutoVariableString("m_foodLossTurns"), m_syncArchive),
      m_foodLossAmounts(AutoVariableString("m_foodLossAmounts"), m_syncArchive),
      m_foodLossPopulations(AutoVariableString("m_foodLossPopulations"), m_syncArchive),
      m_cityTrade(AutoVariableString("m_cityTrade"), m_syncArchive),
      m_yieldPreferences(AutoVariableString("m_yieldPreferences"), m_syncArchive),
      m_unimprovedResources(AutoVariableString("m_unimprovedResources"), m_syncArchive),
      m_powerSurplus(AutoVariableString("m_powerSurplus"), m_syncArchive,
                     GameCore::FixedPoint(0), false),
      m_defaultBuildPresentValue(AutoVariableString("m_defaultBuildPresentValue"), m_syncArchive,
                                 GameCore::FixedPoint(0), false),
      m_reservations(AutoVariableString("m_reservations"), m_syncArchive),
      m_eventHandles(AutoVariableString("m_eventHandles"), m_syncArchive),
      m_eventTrees(AutoVariableString("m_eventTrees"), m_syncArchive),
      m_numBuildings(AutoVariableString("m_numBuildings"), m_syncArchive),
      m_numDistricts(AutoVariableString("m_numDistricts"), m_syncArchive),
      m_numImprovements(AutoVariableString("m_numImprovements"), m_syncArchive),
      m_threadedEvaluator(),
      m_plotEvaluations(),
      m_buildingEvaluations(AutoVariableString("m_buildingEvaluations"), m_syncArchive),
      m_districtEvaluations(AutoVariableString("m_districtEvaluations"), m_syncArchive),
      m_improvementEvaluations(AutoVariableString("m_improvementEvaluations"), m_syncArchive),
      m_unitEvaluations(AutoVariableString("m_unitEvaluations"), m_syncArchive),
      m_projectEvaluations(AutoVariableString("m_projectEvaluations"), m_syncArchive),
      m_cachedUnitEvaluations(AutoVariableString("m_cachedUnitEvaluations"), m_syncArchive),
      m_currentYields(AutoVariableString("m_currentYields"), m_syncArchive),
      m_currentBaseYields(AutoVariableString("m_currentBaseYields"), m_syncArchive),
      m_currentGpps(AutoVariableString("m_currentGpps"), m_syncArchive) {
    Context::Globals::GetLogging()->SetLogFileName(
        AI_CITY_BUILD_LOGGING, L"AI_CityBuild.csv", 0,
        "Game Turn, Player, City, Food Adv., Prod. Adv., Construct, Order Source");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_CITY_BUILD_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x1fd82e0
void CityBuild::DoFoundCity() {
    InitializePlotAnalyzers();
    CalculateYields();

    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    ::Types::Vector<GameCore::FixedPoint, ::Types::LinearAlloc::Default<1, 0>> yieldAdvantages;
    yieldAdvantages.assign(numYields, GameCore::FixedPoint(0.0f));
    for (uint i = 0; i < numYields; ++i) {
        yieldAdvantages[i] = YieldAdvantage(static_cast<GameCore::YieldTypes>(i), true);
    }

    GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    owner.GetGrandStrategicAI().OnFoundCity(m_pCity);
    owner.GetGrandStrategicAI().GetUnitProduction().CalculateBestUnitsInCity(
        m_pCity, m_cityUnitEfficiencies);
    m_cityPlanner->InitializeCityPriorities(yieldAdvantages, m_yieldPreferences.edit());

    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_CITY_BUILD_LOGGING);
    const char* cityName = m_pCity->GetName();
    if (log) {
        ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> yieldSummary("");
        ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> yieldEntry;
        int yieldIndex = 0;
        for (const GameCore::FixedPoint& preference : m_yieldPreferences.get()) {
            yieldEntry.Format("%s: %3.1f, ",
                              Definitions::GetYieldDefinitions().At(yieldIndex)->GetYieldType(),
                              preference.AsFloat());
            yieldSummary += yieldEntry;
            ++yieldIndex;
        }
        log->Message("%d, %d, %s, %3.2f, %3.2f, , %s, ",
                     Context::Globals::GetGame()->GetCurrentGameTurn(),
                     static_cast<int>(m_pCity->GetOwner()), cityName,
                     yieldAdvantages[static_cast<int>(GameCore::YIELD_FOOD)].AsFloat(),
                     yieldAdvantages[static_cast<int>(GameCore::YIELD_PRODUCTION)].AsFloat(),
                     yieldSummary.c_str());
    }

    auto shouldContinue = [] { return GameCore::AI::OffTurnProcessingStatus::PROCESSED_CONTINUE; };
    DoOffTurn(shouldContinue);
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    AnalyzeTerrain();
    if (Context::Globals::GetLogging()->GetTypeLevel(0x8e162635u)) LogAnalyzedPlots();

    if (!m_eventHandles.get().at(0).IsEmpty()) {
        ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> cityName;
        cityName.Format("City %s", m_pCity->GetName());
        auto* tree = owner.GetBehaviorTreeManager().CreateBehaviorTree(
            m_eventHandles.get().at(0).c_str(), cityName.c_str(), nullptr, nullptr);
        if (tree) {
            tree->AddToAiControl(owner, GameCore::AI::Control::ControlPriority(2));
            m_eventTrees.edit()[0] = tree->GetTreeId();
            owner.GetAiControlManager().AssignCity(m_pCity->GetID(), tree->GetControlId());
        }
    }
}

// Linux XP2 RVA 0x1fdb870
void CityBuild::CalculateDefendersNeeded() {
    GameCore::Player::Instance& player =
        Context::Globals::GetPlayer(m_pCity->GetOwner());
    const GameCore::FixedPoint standingArmyDesired = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint(1), GameCore::PSEUDOYIELD_STANDING_ARMY_NUMBER,
        &player, GameCore::PlayerTypes(-1));
    m_desiredDefenders = (standingArmyDesired * GameCore::FixedPoint(
        std::sqrt(static_cast<float>(m_pCity->GetPopulation())))).AsInt();

    ::Types::Vector<GameCore::Unit::Instance*,
        ::Types::LinearAlloc::Default<1, 0>> defenders;
    for (GameCore::Unit::Instance& unit : player.EditUnits()) {
        if (unit.GetAIType() == GameCore::UnitAITypes(4) &&
            unit.GetBarbarianTribeIndex() == m_pCity->GetID()) {
            if (unit.GetParkCharges() > 0 &&
                player.GetCultureAI().GetBestParkSpot() >= 0) {
                unit.SetAIType(GameCore::UnitAITypes(3));
                unit.SetBarbarianTribeIndex(-1);
            } else {
                defenders.push_back(&unit);
            }
        }
    }

    GameCore::Unit::Instance** weakestDefender = std::min_element(
        defenders.begin(), defenders.end(),
        [](const GameCore::Unit::Instance* lhs, const GameCore::Unit::Instance* rhs) {
            return lhs->GetCombat(false) < rhs->GetCombat(false);
        });

    for (GameCore::Unit::Instance& unit : player.EditUnits()) {
        if (!(unit.GetAIType() == GameCore::UnitAITypes(3) ||
              (player.GetUnits().GetCount() > 2 * player.GetCities().GetCount() &&
               unit.GetAIType() == GameCore::UnitAITypes(2) &&
               UnitProduction::DefaultUnitAi(unit.GetType()) == GameCore::UnitAITypes(3))) ||
            unit.GetAiController() != GameCore::IDType(-1) ||
            !(unit.GetDomain() == GameCore::DomainTypes(2) ||
              (unit.GetDomain() == GameCore::DomainTypes(0) &&
               m_pCity->GetPlot()->IsCoastalLand(-1)))) continue;
        if (unit.GetParkCharges() > 0 && player.GetCultureAI().GetBestParkSpot() >= 0) continue;

        if (static_cast<int>(defenders.size()) < m_desiredDefenders.get()) {
            unit.SetAIType(GameCore::UnitAITypes(4));
            unit.SetBarbarianTribeIndex(m_pCity->GetID());
            defenders.push_back(&unit);
            weakestDefender = std::min_element(
                defenders.begin(), defenders.end(),
                [](const GameCore::Unit::Instance* lhs, const GameCore::Unit::Instance* rhs) {
                    return lhs->GetCombat(false) < rhs->GetCombat(false);
                });
        } else {
            if (weakestDefender == defenders.end() ||
                (*weakestDefender)->GetCombat(false) >= unit.GetCombat(false)) continue;
            GameCore::Unit::Instance* weakling = *weakestDefender;
            weakling->SetAIType(GameCore::UnitAITypes(3));
            weakling->SetBarbarianTribeIndex(-1);
            unit.SetAIType(GameCore::UnitAITypes(4));
            unit.SetBarbarianTribeIndex(m_pCity->GetID());
            defenders.erase(weakestDefender);
            defenders.push_back(&unit);
            weakestDefender = std::min_element(
                defenders.begin(), defenders.end(),
                [](const GameCore::Unit::Instance* lhs, const GameCore::Unit::Instance* rhs) {
                    return lhs->GetCombat(false) < rhs->GetCombat(false);
                });
        }
    }

    const int numDefenders = static_cast<int>(defenders.size());
    m_defendersNeeded = m_desiredDefenders.get() - numDefenders;
}

// Linux XP2 RVA 0x1fdda00
void CityBuild::CalculateDistrictValues() {
    if (!m_plotEvaluations.size()) return;
    const GameCore::AI::CityPlotInfo& cityCenter = m_plotEvaluations[0].GetEvaluation();
    if (!(cityCenter.Location == m_pCity->GetLocation())) return;

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::Building>& buildings = Definitions::GetBuildingDefinitions();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::District>& districts = Definitions::GetDistrictDefinitions();
    unsigned int numDistricts = districts.GetCount();
    unsigned int numPlotEvaluations = m_plotEvaluations.size();
    ::Types::Vector<GameCore::FixedPoint, ::Types::LinearAlloc::Default<1, 0>> districtBonuses;
    districtBonuses.assign(numDistricts, GameCore::FixedPoint(0));

    for (GameCore::Definition::Building* const& building : buildings) {
        GameCore::BuildingTypes buildingType =
            GameCore::BuildingTypes(building->GetCollectionIndex());
        bool shouldConsider = true;
        for (const GameCore::Definition::MutuallyExclusiveBuilding* const& exclusive :
             building->GetMutuallyExclusiveBuildingReference()) {
            if (!exclusive) continue;
            GameCore::BuildingTypes eExclusiveBuilding = GameCore::BuildingTypes(
                exclusive->GetMutuallyExclusiveBuildingReference()->GetCollectionIndex());
            if (m_pCity->GetBuildings().HasBuilding(eExclusiveBuilding) ||
                eExclusiveBuilding < buildingType) {
                shouldConsider = false;
                break;
            }
        }

        if (shouldConsider &&
            cityCenter.BuildingAdjacencyBonuses[static_cast<int>(buildingType)] > GameCore::FixedPoint(0)) {
            if (building->GetPrereqDistrictReference() && !building->IsMustPurchase()) {
                GameCore::DistrictTypes district = GameCore::DistrictTypes(
                    building->GetPrereqDistrictReference()->GetCollectionIndex());
                const GameCore::Player::Instance& cityOwner =
                    Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
                district = cityOwner.GetDistricts().GetBuildDistrict(district);
                if (district != GameCore::DistrictTypes(-1) &&
                    cityCenter.BuildingAdjacencyBonuses[static_cast<int>(buildingType)] >
                        GameCore::FixedPoint(0) &&
                    (m_pCity->GetDistricts().GetNumDistrictsOfType(district, true, true) == 0 ||
                     m_pCity->GetDistricts().AreAllPillaged(district))) {
                    districtBonuses[static_cast<int>(district)] +=
                        cityCenter.BuildingAdjacencyBonuses[static_cast<int>(buildingType)];
                }
            }
        }

        const GameCore::Player::Instance& owner =
            Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
        if (building->IsRequiresPlacement()) continue;
        for (const GameCore::Definition::Building* const& dependentBuilding :
             building->GetDependentBuildingCollection()) {
            if (!dependentBuilding) continue;
            GameCore::BuildingTypes dependentType =
                GameCore::BuildingTypes(dependentBuilding->GetCollectionIndex());
            dependentType = owner.GetCities().GetBuildBuilding(dependentType);
            if (dependentType == GameCore::BuildingTypes(-1)) continue;
            GameCore::FixedPoint dependentValue =
                m_buildingEvaluations.get()[static_cast<int>(dependentType)];
            if (dependentValue > GameCore::FixedPoint(0)) {
                m_buildingEvaluations.edit()[building->GetCollectionIndex()] +=
                    dependentValue;
            }
        }
    }

    for (unsigned int i = 0; i < numDistricts; ++i) {
        if (districtBonuses[i] != GameCore::FixedPoint(0)) {
            for (unsigned int j = 0; j < numPlotEvaluations; ++j) {
                GameCore::FixedPoint& curValue =
                    m_districtEvaluations.edit()[j * numDistricts + i];
                if (curValue > GameCore::FixedPoint(0)) {
                    if (j == 0) curValue = 0;
                    curValue += districtBonuses[i];
                }
            }
        }
    }
}

// Linux XP2 RVA 0x1fdd340
GameCore::AI::Control::ControlPriority CityBuild::CalculateIsUnderThreat() {
    const GameCore::Player::Instance* cityOwner =
        &Context::Globals::GetPlayer(m_pCity->GetOwner());
    const GameCore::AI::CivKnowledge& knowledge =
        cityOwner->GetTargets().GetKnowledgeBase();
    const GameCore::District::Instance& district = m_pCity->GetDistrict();
    GameCore::FixedPoint cityStrength = district.GetDefenseStrength(true);
    m_underAttack = false;

    GameCore::AI::CivKnowledge::ArmyInfo armyInfo;
    for (GameCore::PlayerTypes player : Player::Manager::GetInstance().GetAliveIDs()) {
        if (player != cityOwner->GetID() && !cityOwner->GetDiplomacy().HasDeclaredFriendship(player)) {
            const GameCore::Player::Instance& opponent =
                Player::Manager::GetInstance().GetPlayer(player);
            bool atWar = cityOwner->IsAtWarWith(player) && !opponent.IsBarbarian();
            bool canWar = atWar || cityOwner->GetDiplomacy().HasBeenDenouncedBy(player) ||
                cityOwner->GetDiplomacy().HasDenounced(player) || opponent.IsBarbarian();
            GameCore::FixedPoint excessStrengthNeeded = canWar
                ? GameCore::FixedPoint(5)
                : std::max(GameCore::FixedPoint(20),
                    m_pCity->GetDistrict().GetBaseDefenseStrengthModifiers(nullptr, false));
            const int CLOSE_RANGE = 5;
            if (!((opponent.IsMajor() || opponent.IsBarbarian() || atWar) &&
                  ((district.GetDamage(
        GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) || !cityOwner->GetMilitaryAI().HasActiveOperationAgainst(
                      player, false, m_pCity->GetLocation(), CLOSE_RANGE)))) {
                continue;
            }

            if (knowledge.GetArmyAt(player, m_pCity->GetLocation(), (Player::Manager::GetInstance().GetPlayer(player).IsMajor() ? 5 : 3), armyInfo,
                                    0, 2, false) > 0) {
                GameCore::FixedPoint armyStrength(0);
                int numUnitsClose = 0;
                for (GameCore::AI::CivKnowledge::ArmyUnitInfo& unitInfo : armyInfo) {
                    const GameCore::Definition::Unit* const& unitDefinition =
                        Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unitInfo.UnitType));
                    GameCore::FixedPoint combatStrength(std::max(
                        unitDefinition->GetCombat(),
                        std::max(unitDefinition->GetRangedCombat(),
                                 unitDefinition->GetBombard() > 0
                                     ? unitDefinition->GetBombard() + 20 : 0)));
                    bool isScout = unitDefinition->GetPseudoYieldReference() &&
                        unitDefinition->GetPseudoYieldReference()->GetCollectionIndex() ==
                            static_cast<uint>(GameCore::PSEUDOYIELD_UNIT_EXPLORER);
                    bool isThreat = unitDefinition->GetBombard() > 0 ||
                        (unitDefinition->GetRangedCombat() > 0 &&
                         combatStrength > cityStrength - GameCore::FixedPoint(15)) ||
                        combatStrength > cityStrength - GameCore::FixedPoint(5);
                    if (isThreat && !isScout &&
                        (!Player::Manager::GetInstance().IsBarbarian(player) ||
                         !Barbarian::Manager::Get().IsDefender(unitInfo.UnitType))) {
                        armyStrength += combatStrength *
                            GameCore::FixedPoint(static_cast<int>(unitInfo.Num));
                    }
                }
                knowledge.GetArmyAt(player, m_pCity->GetLocation(), 2, armyInfo, 5, 2, false);
                for (GameCore::AI::CivKnowledge::ArmyUnitInfo& unitInfo : armyInfo)
                    numUnitsClose += static_cast<int>(unitInfo.Num);
                if (numUnitsClose > 2) m_underAttack = true;
                if ((atWar && m_underAttack.get()) || armyStrength >= cityStrength + excessStrengthNeeded) {
                    int baseCityPriority = 2;
                    if (m_pCity->GetDistricts().GetList().size() > 2) ++baseCityPriority;
                    if (m_pCity->IsCapital()) baseCityPriority += 2;
                    if (m_pCity->GetBuildings().HasAnyWonders()) ++baseCityPriority;
                    baseCityPriority += m_pCity->GetPopulation() / 5;
                    if (!canWar) baseCityPriority = std::min(baseCityPriority, 1);
                    return GameCore::AI::Control::ControlPriority(baseCityPriority);
                }
            }
        }
    }
    return GameCore::AI::Control::ControlPriority(-1);
}

// Linux XP2 RVA 0x1fd82b0
GameCore::Player::ComponentID CityBuild::GetComponentID() const {
    return GameCore::Player::ComponentID(
        m_playerOwner.get(), m_cityAiID.get(), GameCore::Player::ComponentID::AI_CITYBUILD);
}

// Linux XP2 RVA 0x1fdd0c0
bool CityBuild::IsValidReservation(const GameCore::AI::CityPlotReservationInfo& reservation) const {
    if (reservation.Controller == GameCore::IDType(-1)) return false;
    const GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    return owner.GetAiControlManager().Find(reservation.Controller) != nullptr;
}

// Linux XP2 RVA 0x1fda8f0
void CityBuild::PostAutoArchiveCreate() {
    InitializeArchive();
    m_pCity = Context::Globals::GetPlayer(m_playerOwner.get()).GetCities().Find(m_cityId.get());
    m_pCity->SetCityBuildAI(this);
}

// Linux XP2 RVA 0x1fdf8b0
void CityBuild::ReleaseReservation(int curHold, GameCore::IDType controller) {
    if (m_reservations.get()[static_cast<std::size_t>(curHold)].Controller == controller) {
        GameCore::AI::CityPlotReservationInfo empty;
        m_reservations.edit()[static_cast<std::size_t>(curHold)] = std::move(empty);
    }
}

// Linux XP2 RVA 0x1fd8240
void CityBuild::InitializePostLoad() {
    m_managedWorkingContract.edit().InitializePostLoad();
    for (GameCore::AI::Control::Handle& contract : m_managedContracts.edit())
        contract.InitializePostLoad();
}

// Linux XP2 RVA 0x1fded00
GameCore::FixedPoint CityBuild::CachedPresentValueOf(GameCore::UnitTypes unit) const {
    if (m_plotEvaluations.size() <= 0) return ValueManager::INVALID_PV;
    GameCore::FixedPoint value(0);
    if (unit != GameCore::UnitTypes(-1))
        value = m_cachedUnitEvaluations.get().at(static_cast<std::size_t>(static_cast<int>(unit)));
    return value;
}

// Linux XP2 RVA 0x1fdf250
bool CityBuild::DefensiveBuildsOnly() const {
    const GameCore::Player::Instance& owner =
        GameCore::Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
    return !owner.GetMilitaryAI().IsOnWarFooting() ? IsUnderThreat() &&
        (m_pCity->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 ||
         m_underAttack.get()) : true;
}

// Linux XP2 RVA 0x1fdb2e0
GameCore::FixedPoint CityBuild::PresentValueOf(GameCore::UnitTypes unit) const {
    if (m_plotEvaluations.size() <= 0) return ValueManager::INVALID_PV;
    GameCore::FixedPoint value(0);
    if (unit != GameCore::UnitTypes(-1))
        value = m_plotEvaluations[0].GetEvaluation().UnitPresentValue[static_cast<int>(unit)];
    return value;
}

// Linux XP2 RVA 0x1fdead0
GameCore::FixedPoint CityBuild::OddsOfBuilding(GameCore::BuildingTypes building, int) const {
    if (m_pCity->GetBuildQueue().HasProductionProgress(building)) return GameCore::FixedPoint(1.0f);
    GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    (void)owner.GetAiControlManager();
    for (const GameCore::AI::Control::Handle& contract : m_managedContracts.get()) {
        if (contract != nullptr) {
            const GameCore::AI::Control::UnitRequestContract* request =
                contract.As<GameCore::AI::Control::UnitRequestContract>();
            if (request->GetBuilding() == building) return GameCore::FixedPoint(0.8f);
        }
    }
    return GameCore::FixedPoint(0.5f);
}

// Linux XP2 RVA 0x1fda930
void CityBuild::UpdateWorkingContract() {
    if (m_managedWorkingContract.get() != nullptr) {
        if (!m_managedWorkingContract.get()->Validate(*this)) {
            m_managedWorkingContract.edit()->CancelContract();
            m_pCity->EditBuildQueue().PopFront();
        } else if (!m_managedWorkingContract.edit()->Update(*this)) {
            if (m_managedWorkingContract.get()->GetProgress() !=
                GameCore::AI::Control::Contract::ContractProgress::CP_COMPLETED)
                m_managedWorkingContract.edit()->FailContract();
        } else if (m_managedWorkingContract.get()->GetProgress() ==
                   GameCore::AI::Control::Contract::ContractProgress::CP_CANCELLED) {
            m_pCity->EditBuildQueue().PopFront();
        } else {
            return;
        }
        m_managedWorkingContract.edit().Release();
    }
}

// Linux XP2 RVA 0x1fd7dd0
bool CityBuild::ReceiveContract(GameCore::AI::Control::Handle& contract) {
    if (contract->Validate(*this)) {
        m_managedContracts.edit().push_back(contract);
        contract->LogContract(Context::Globals::GetLogging()->GetLogFile(AI_CITY_BUILD_LOGGING), *this);
        if (contract->GetPresentValue() > m_defaultBuildPresentValue.get() &&
            m_pCity->GetTurnCityFounded() + 1 >= GameCore::Game::GetInstance().GetCurrentGameTurn())
            m_pCity->EditBuildQueue().Clear();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x1fda530
bool CityBuild::BuildUnit(GameCore::UnitTypes unit, GameCore::FixedPoint presentValue) {
    GameCore::City::BuildQueue& queue = m_pCity->EditBuildQueue();
    if (!queue.CanTrain(unit, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false))
        return false;
    const GameCore::MilitaryFormationTypes formation = m_pCity->GetBuildQueue().GetBestFormationFor(unit);
    GameCore::City::Operations::Request request;
    GameCore::City::Operations::Build::MakeRequest(unit, formation, &request);
    if (!GameCore::City::Operations::Manager::Get().CanStart(m_pCity, request, false, nullptr)) return false;
    GameCore::City::Operations::Manager::Edit().Add(
        m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
    m_defaultBuildPresentValue = presentValue;
    return true;
}

// Linux XP2 RVA 0x1fda630
bool CityBuild::BuildProject(GameCore::ProjectTypes project, GameCore::FixedPoint presentValue) {
    const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
    if (!queue.CanAdvance(project, false, nullptr, false)) return false;
    GameCore::City::Operations::Request request;
    GameCore::City::Operations::Build::MakeRequest(project, &request);
    if (!GameCore::City::Operations::Manager::Get().CanStart(m_pCity, request, false, nullptr)) return false;
    GameCore::City::Operations::Manager::Edit().Add(
        m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
    m_defaultBuildPresentValue = presentValue;
    return true;
}

// Linux XP2 RVA 0x1fda0f0
GameCore::ProjectTypes CityBuild::GetBestProject(GameCore::FixedPoint& presentValue) const {
    if (m_plotEvaluations.size() <= 0) return GameCore::ProjectTypes(-1);
    const GameCore::AI::CityPlotInfo& evaluation = m_plotEvaluations[0].GetEvaluation();
    if (!evaluation.ProjectPresentValue) return GameCore::ProjectTypes(-1);
    const uint numProjects = Definitions::GetProjectDefinitions().GetCount();
    GameCore::ProjectTypes best = static_cast<GameCore::ProjectTypes>(-1);
    presentValue = ValueManager::INVALID_PV;
    for (uint i = 0; i < numProjects; ++i) {
        if (static_cast<uint>(m_pCity->GetBuildQueue().GetCurrentProductionProject()) == i) continue;
        if (evaluation.ProjectPresentValue[i] > presentValue) {
            presentValue = evaluation.ProjectPresentValue[i];
            best = GameCore::ProjectTypes(i);
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdaa10
void CityBuild::CheckGrowth() {
    const bool favorFood = m_pCity->GetGrowth().GetFoodSurplus() < GameCore::FixedPoint(1) &&
        m_pCity->GetGrowth().GetHousing() > m_pCity->GetPopulation();
    const bool favored = m_pCity->GetCitizens().IsYieldFavored(GameCore::YIELD_FOOD);
    if (favorFood) {
        if (favored) return;
        GameCore::City::Commands::Request request;
        GameCore::City::Commands::SetFocus::MakeRequest(GameCore::YIELD_FOOD, true, &request);
        GameCore::City::Commands::Manager::Edit().Start(m_pCity, nullptr, request);
    } else if (favored) {
        GameCore::City::Commands::Request request;
        GameCore::City::Commands::SetFocus::MakeRequest(GameCore::YIELD_FOOD, false, &request);
        GameCore::City::Commands::Manager::Edit().Start(m_pCity, nullptr, request);
    }
}

// Linux XP2 RVA 0x1fdeda0
bool CityBuild::HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict,
                           bool mayHaveImprovement) const {
    for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
        if (!info.Owned || info.Feature != feature) continue;
        if (!mayHaveDistrict && info.HasDistrict) continue;
        if (!mayHaveImprovement && info.HasImprovement) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x1fdb360
GameCore::FixedPoint CityBuild::PresentValueOf(
        GameCore::BuildingTypes building, const GameCore::Map::Plot::Instance* plot) const {
    if (building == GameCore::BuildingTypes(-1)) return GameCore::FixedPoint(0);
    const GameCore::Definition::Building* definition =
        Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    const bool wonder = definition->IsIsWonder();
    if (plot) {
        if (!wonder) return GameCore::FixedPoint(0);
        const GameCore::PlotCoord location = plot->GetLocation();
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
            if (info.Location == location) return info.BuildingAdjacencyBonuses[static_cast<int>(building)];
        }
        return GameCore::FixedPoint(0);
    }
    if (wonder) return GameCore::FixedPoint(0);
    return m_plotEvaluations[0].GetEvaluation().BuildingAdjacencyBonuses[static_cast<int>(building)];
}

// Linux XP2 RVA 0x1fdb460
GameCore::FixedPoint CityBuild::PresentValueOf(
        GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance* plot) const {
    if (district == GameCore::DistrictTypes(-1)) return GameCore::FixedPoint(0);
    if (plot) {
        const GameCore::PlotCoord location = plot->GetLocation();
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
            if (info.Location == location) return info.DistrictPresentValue[static_cast<int>(district)];
        }
    } else {
        GameCore::FixedPoint best(0);
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            if (evaluation.GetEvaluation().Location.IsValid() &&
                evaluation.GetEvaluation().DistrictPresentValue) {
                const GameCore::FixedPoint value =
                    evaluation.GetEvaluation().DistrictPresentValue[static_cast<int>(district)];
                best = best > value ? best : value;
            }
        }
        return best;
    }
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x1fdca40
GameCore::FixedPoint CityBuild::PresentValueOf(
        GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance* plot) const {
    GameCore::FixedPoint best = ValueManager::INVALID_PV;
    if (improvement == GameCore::ImprovementTypes(-1)) return best;
    if (plot) {
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
            if (plot->GetLocation() == info.Location)
                return info.ImprovementPresentValue[static_cast<int>(improvement)];
        }
        return best;
    }
    for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        if (evaluation.GetEvaluation().Location.IsValid() &&
            evaluation.GetEvaluation().ImprovementPresentValue &&
            evaluation.GetEvaluation().Owned &&
            !IsValidReservation(*evaluation.GetEvaluation().Reservation)) {
            const GameCore::FixedPoint value =
                evaluation.GetEvaluation().ImprovementPresentValue[static_cast<int>(improvement)];
            best = best > value ? best : value;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdebb0
GameCore::FixedPoint CityBuild::OddsOfBuilding(GameCore::UnitTypes unit, int) const {
    if (m_pCity->GetBuildQueue().HasProductionProgress(unit)) return GameCore::FixedPoint(1);
    if (!m_pCity->GetBuildQueue().CanTrain(
            unit, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false))
        return GameCore::FixedPoint(0);
    GameCore::Player::Instance& owner = Context::Globals::GetPlayer(m_pCity->GetOwner());
    (void)owner.GetAiControlManager();
    int priority = 0;
    for (const GameCore::AI::Control::Handle& contract : m_managedContracts.get()) {
        if (contract != nullptr &&
            contract.As<GameCore::AI::Control::UnitRequestContract>()->GetUnit() == unit)
            priority = priority > contract->GetPriority() ? priority : contract->GetPriority();
    }
    return GameCore::FixedPoint(static_cast<float>(priority) * 0.2f + 0.5f);
}

// Linux XP2 RVA 0x1fda3c0
bool CityBuild::BuildBuilding(GameCore::BuildingTypes building, GameCore::FixedPoint presentValue,
                              GameCore::PlotCoord location) {
    GameCore::City::BuildQueue& queue = m_pCity->EditBuildQueue();
    if (m_pCity->GetBuildings().HasBuilding(building) &&
        !m_pCity->GetBuildings().IsPillaged(building)) return false;
    if (!queue.CanConstruct(building, false, GameCore::PlotCoord(), nullptr, false, false, false, false, false))
        return false;
    GameCore::City::Operations::Request request;
    GameCore::City::Operations::Build::MakeRequest(building, &request);
    if (location.IsValid())
        GameCore::City::Operations::Build::EditParameters(request)->SetLocation(location);
    if (!GameCore::City::Operations::Manager::Get().CanStart(m_pCity, request, false, nullptr))
        return false;
    GameCore::City::Operations::Manager::Edit().Add(
        m_pCity, request, GameCore::City::Operations::Request::USE_REQUEST);
    m_defaultBuildPresentValue = presentValue;
    return true;
}

// Linux XP2 RVA 0x1fda1f0
GameCore::UnitTypes CityBuild::GetBestUnit(GameCore::FixedPoint& presentValue,
                                            bool mustHavePrereqs, bool mustBeMilitary) const {
    if (!m_plotEvaluations.size()) return GameCore::UnitTypes(-1);
    const GameCore::AI::CityPlotInfo& cityCenter = m_plotEvaluations[0].GetEvaluation();
    if (!cityCenter.UnitPresentValue) return GameCore::UnitTypes(-1);
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const GameCore::Tag::Repository* tags = Context::Globals::GetTags();
    presentValue = ValueManager::INVALID_PV;
    GameCore::UnitTypes best = static_cast<GameCore::UnitTypes>(-1);
    for (GameCore::Definition::Unit* const& definition : unitDefinitions) {
        const GameCore::UnitTypes unit =
            GameCore::UnitTypes(definition->GetCollectionIndex());
        if (definition->IsFoundCity() || definition->GetBuildCharges() > 0) continue;
        if (mustHavePrereqs &&
            (!m_pCity->GetBuildQueue().CanTrain(
                 unit, false, nullptr, GameCore::MilitaryFormationTypes(0), false, false) ||
             definition->IsMustPurchase()))
            continue;
        if (mustBeMilitary &&
            (!definition->GetCombat() || !definition->GetPromotionClass() ||
             tags->HasTag(definition->GetTypeHash(), "CLASS_RECON")))
            continue;
        if (cityCenter.UnitPresentValue[static_cast<int>(unit)] > presentValue) {
            presentValue = cityCenter.UnitPresentValue[static_cast<int>(unit)];
            best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdc860
const GameCore::Map::Plot::Instance* CityBuild::GetBestLocationFor(
        GameCore::ImprovementTypes improvement, GameCore::ResourceTypes resource,
        bool checkResource) const {
    if (improvement == GameCore::ImprovementTypes(-1)) return nullptr;
    (void)GameCore::City::CityHexspace::GetNumPlots();
    GameCore::PlotCoord bestLocation;
    GameCore::FixedPoint bestValue(0);
    for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
        if (!info.Location.IsValid() || IsValidReservation(*info.Reservation) ||
            !info.Owned || !info.CanBuildImprovement)
            continue;
        const int index = static_cast<int>(improvement);
        if (!(info.ImprovementPresentValue[index] > ValueManager::INVALID_PV)) continue;
        if (resource != GameCore::ResourceTypes(-1) && info.Resource != resource) continue;
        if (bestLocation.IsValid() && !(info.ImprovementPresentValue[index] > bestValue)) continue;
        if (checkResource) {
            const GameCore::Map::Plot::Instance* const plot =
                Context::Globals::GetMap()->GetPlot(info.Location);
            if (info.Resource == GameCore::ResourceTypes(-1) ||
                !Context::Globals::GetMap()->GetImprovementBuilder().CanHaveImprovement(plot, improvement, m_pCity->GetOwner(), false))
                continue;
        }
        bestLocation = info.Location;
        bestValue = info.ImprovementPresentValue[index];
    }
    if (bestLocation.IsValid()) return Context::Globals::GetMap()->GetPlot(bestLocation);
    return nullptr;
}

// Linux XP2 RVA 0x1fdf600
int CityBuild::TryReservePlot(const GameCore::PlotCoord& location, GameCore::IDType controller,
                              GameCore::FixedPoint value, uint tag) {
    const GameCore::Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(location);
    if (!plot || plot->GetCityAttributes().GetOwningCity().GetID() != m_pCity->GetID()) return -1;
    const int curHold = GameCore::City::CityHexspace::GetCityIndexFromPlot(m_pCity, plot);
    for (GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        if (!(evaluation.GetEvaluation().Location == plot->GetLocation())) continue;
        GameCore::AI::CityPlotReservationInfo& reservation = evaluation.GetReservation();
        if (reservation.Controller != controller && IsValidReservation(reservation)) {
            static const GameCore::FixedPoint DELTA_RESERVATION_VALUE(20);
            if (!(value > reservation.Value + DELTA_RESERVATION_VALUE)) return -1;
            reservation.Controller = controller;
            reservation.Value = value;
            reservation.Tag = tag;
            return curHold;
        }
        reservation.Controller = controller;
        reservation.Value = value;
        reservation.Tag = tag;
        return curHold;
    }
    return -1;
}

// Linux XP2 RVA 0x1fd8cb0
GameCore::AI::OffTurnProcessingStatus CityBuild::DoOffTurn(
        GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (!m_doneOffTurn.get()) {
        const GameCore::Player::Instance& playerOwner =
            GameCore::Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
        if (!playerOwner.GetResearchAI().HasAnalyzedTechTree() ||
            !playerOwner.GetCultureAI().HasAnalyzedPolicyTree() ||
            !playerOwner.GetDiplomaticAI().HasAnalyzedDiplomaticRelations())
            return GameCore::AI::OffTurnProcessingStatus::PROCESSED_CONTINUE;
        m_doneOffTurn = true;
        m_buildingEvaluations.edit();
        m_districtEvaluations.edit();
        m_improvementEvaluations.edit();
        m_unitEvaluations.edit();
        m_projectEvaluations.edit();
        m_cityTrade.edit().Update();
        GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        globalAi.SubmitJob(m_threadedEvaluator, "City Analysis");
        globalAi.RunJobs();
        return shouldContinue();
    }
    return GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
}

// Linux XP2 RVA 0x1fdb640
void CityBuild::CheckForThreat() {
    UpdateBuildQueueForThreat();
    if (!IsUnderThreat() || m_eventTrees.get().at(5) != GameCore::INVALID_ID ||
        m_eventHandles.get().at(5).IsEmpty())
        return;
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    GameCore::AI::Operation::Operation* operation =
        player.GetMilitaryAI().StartMilitaryOperation(GameCore::Utilities::MakeHash(m_eventHandles.get().at(5).c_str()), m_pCity->GetLocation(), true);
    if (!operation) return;
    operation->SetTargetAndRallyPoints(m_pCity->GetLocation(), m_pCity->GetLocation());
    m_eventTrees.edit()[5] = operation->GetTreeManagerId();
    GameCore::AI::BehaviorTree::Manager& treeManager = player.GetBehaviorTreeManager();
    GameCore::AI::BehaviorTree::BehaviorTree* tree =
        treeManager.FindById(operation->GetTreeManagerId());
    if (!tree) return;
    const GameCore::AI::CityKnowledge* cityKnowledge =
        player.GetTargets().GetKnowledgeBase().GetKnownCity(m_pCity->GetComponentID());
    ::String::Basic cityName;
    cityName.Format("Defense %s", m_pCity->GetName());
    tree->ChangeOwnerName(cityName);
    tree->SetPresentValue(cityKnowledge
        ? GameCore::AI::ValueManager::CityValue(*cityKnowledge, &player)
        : GameCore::FixedPoint(0));
    tree->SetRecruitPriority(m_cityThreat.get());
}

// Linux XP2 RVA 0x1fdd100
void CityBuild::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                               bool firstActivation) {
    if (!(m_priority == priority)) return;
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    if (player.IsFreeCities()) {
        m_cityThreat = CalculateIsUnderThreat();
        return;
    }
    if (firstActivation) {
        UpdateWorkingContract();
        m_powerSurplus = m_pCity->GetPower().GetFreePower() - m_pCity->GetPower().GetRequiredPower();
        GameCore::AI::BehaviorTree::Manager& treeManager = player.GetBehaviorTreeManager();
        for (uint& treeId : m_eventTrees.edit()) {
            if (treeId != GameCore::INVALID_ID && !treeManager.FindById(treeId))
                treeId = GameCore::INVALID_ID;
        }
        CalculateDistrictValues();
        m_cityThreat = CalculateIsUnderThreat();
        AnalyzeTerrain();
        AnalyzeCityPlots();
        CalculateFoodCurve();
        CalculateDefendersNeeded();
        player.GetGrandStrategicAI().GetUnitProduction().CalculateBestUnitsInCity(
            m_pCity, m_cityUnitEfficiencies);
        if (Context::Globals::GetLogging()->GetTypeLevel(0x8e162635u)) LogAnalyzedPlots();
    }
    if (player.IsHuman()) return;
    CheckGrowth();
    CheckForThreat();
    CheckForUnitOrBuilding();
    CheckForDistrict();
    CheckForImprovement();
    CheckForWonder();
    if (!m_pCity->GetBuildQueue().Front()) QueueNextBuild();
}

// Linux XP2 RVA 0x1fdc610
void CityBuild::CheckForImprovement() {
    if (m_eventTrees.get().at(3) != GameCore::INVALID_ID ||
        m_eventHandles.get().at(3).IsEmpty())
        return;
    GameCore::ImprovementTypes bestImprovement = GetBestImprovementToMake();
    const GameCore::Map::Plot::Instance* bestPlot =
        GetBestLocationFor(bestImprovement, GameCore::ResourceTypes(-1), false);
    if (bestImprovement == GameCore::ImprovementTypes(-1) || !bestPlot ||
        !(PresentValueOf(bestImprovement, bestPlot) > GameCore::FixedPoint(0)))
        return;
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.Improvement = bestImprovement;
    trigger.Plot = bestPlot;
    trigger.City = m_pCity;
    ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> cityName;
    cityName.Format("City %s", m_pCity->GetName());
    GameCore::AI::BehaviorTree::BehaviorTree* tree =
        player.GetBehaviorTreeManager().CreateOneUseBehaviorTree(m_eventHandles.get().at(3).c_str(), cityName.c_str());
    if (tree) {
        tree->AddToAiControl(player, m_priority.get());
        m_eventTrees.edit()[3] = tree->GetTreeId();
        tree->AssignTrigger(trigger);
    }
}

// Linux XP2 RVA 0x1fdc1b0
void CityBuild::CheckForDistrict() {
    if (m_eventTrees.get().at(2) != GameCore::INVALID_ID ||
        m_eventHandles.get().at(2).IsEmpty())
        return;
    GameCore::PlotCoord districtLocation;
    GameCore::DistrictTypes bestDistrict = GetBestDistrict(districtLocation);
    if (bestDistrict == GameCore::DistrictTypes(-1)) return;
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    const auto& districtDefinition =
        Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(bestDistrict));
    GameCore::TechTypes techNeeded = static_cast<GameCore::TechTypes>(-1);
    if (!player.GetTechs().HasTechFor(bestDistrict))
        techNeeded = GameCore::TechTypes(
            districtDefinition->GetPrereqTechReference()->GetCollectionIndex());
    GameCore::CivicTypes civicNeeded = static_cast<GameCore::CivicTypes>(-1);
    if (!player.GetCulture().HasCivicsFor(bestDistrict))
        civicNeeded = GameCore::CivicTypes(
            districtDefinition->GetPrereqCivicReference()->GetCollectionIndex());
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.District = bestDistrict;
    trigger.Plot = Context::Globals::GetMap()->GetPlot(districtLocation);
    trigger.City = m_pCity;
    trigger.Technology = techNeeded;
    trigger.Civic = civicNeeded;
    ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> cityName;
    cityName.Format("City %s", m_pCity->GetName());
    GameCore::AI::BehaviorTree::BehaviorTree* tree =
        player.GetBehaviorTreeManager().CreateOneUseBehaviorTree(m_eventHandles.get().at(2).c_str(), cityName.c_str());
    if (tree) {
        tree->AddToAiControl(player, m_priority.get());
        m_eventTrees.edit()[2] = tree->GetTreeId();
        tree->AssignTrigger(trigger);
    }
}

// Linux XP2 RVA 0x1fd87c0
void CityBuild::CalculateYields() {
    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    std::fill(m_yields[0].begin(), m_yields[0].end(), 0);
    std::fill(m_yields[1].begin(), m_yields[1].end(), 0);
    for (uint i = 0; i < Definitions::GetYieldDefinitions().GetCount(); ++i) {
        GameAttribute curYield =
            m_pCity->CalculateYield(static_cast<GameCore::YieldTypes>(i), false);
        m_currentYields.edit()[static_cast<int>(i)] = curYield.Value();
        curYield.Modifier().SetMinValue(GameCore::FixedPoint(0));
        curYield.Modifier().SetMaxValue(GameCore::FixedPoint(0));
        m_currentBaseYields.edit()[static_cast<int>(i)] = curYield.Value();
    }
    const GameCore::PlayerTypes ePlayer = m_pCity->GetOwner();
    const GameCore::Map::Instance* const& map = Context::Globals::GetMap();
    map->IterateNeighbors(m_pCity->GetPlot(), 3, [this, map, numYields, ePlayer](
                                const GameCore::Map::Plot::Instance* plot) {
        // Linux XP2 RVA 0x1fe1360
        const GameCore::City::Instance* workingCity =
            map->GetCityPlots().GetWorkingCity(plot->GetLocation());
        for (uint i = 0; i < numYields; ++i) {
            const int amount = plot->GetYield(static_cast<GameCore::YieldTypes>(i), ePlayer, false);
            m_yields[1][i] += amount;
            if (workingCity == m_pCity) m_yields[0][i] += amount;
        }
    });
    m_cachedUnitEvaluations.edit().clear();
    auto&& r_ = m_unitEvaluations.get();
    std::copy(r_.begin(), r_.end(),
              std::back_inserter(m_cachedUnitEvaluations.edit()));
}

// Linux XP2 RVA 0x1fd9e00
GameCore::BuildingTypes CityBuild::GetBestBuilding(GameCore::FixedPoint& presentValue,
                                                   bool mustHavePrereqs,
                                                   bool mustBeMilitary) const {
    if (!m_plotEvaluations.size()) return GameCore::BuildingTypes(-1);
    const GameCore::AI::CityPlotInfo& center = m_plotEvaluations[0].GetEvaluation();
    if (!center.BuildingAdjacencyBonuses) return GameCore::BuildingTypes(-1);

    const auto& buildings = Definitions::GetBuildingDefinitions();
    presentValue = ValueManager::INVALID_PV;
    GameCore::BuildingTypes best = static_cast<GameCore::BuildingTypes>(-1);
    for (GameCore::Definition::Building* const& building : buildings) {
        GameCore::BuildingTypes buildingType =
            static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
        if (m_pCity->GetBuildQueue().NumEntries(buildingType) > 0) continue;
        if (mustBeMilitary && building->GetDefenseModifier() <= 0 &&
            building->GetOuterDefenseStrength() <= 0) continue;

        GameCore::Requirements::Results res;
        const bool canConstructNow = m_pCity->GetBuildQueue().CanConstruct(
            buildingType, res, false, false, false, false, false);
        if (mustHavePrereqs && (!canConstructNow || building->IsMustPurchase())) continue;

        GameCore::FixedPoint buildingValue = center.BuildingAdjacencyBonuses[static_cast<int>(buildingType)];
        const GameCore::AI::BuildingPreference preference = m_cityPlanner->GetWonderPreference(buildingType);
        if (preference == GameCore::AI::BuildingPreference(-1)) {
            buildingValue *= GameCore::FixedPoint(0.5f);
        } else {
            if (building->IsMustPurchase() && building->GetPurchaseYieldReference() &&
                building->GetPurchaseYieldReference()->GetCollectionIndex() ==
                    static_cast<uint32_t>(GameCore::YIELD_FAITH)) {
                const GameCore::Player::Instance& cityOwner =
                    GameCore::Player::Manager::GetInstance().GetPlayer(m_pCity->GetOwner());
                if (cityOwner.GetReligion().CanAffordBuilding(m_pCity->GetID(), buildingType))
                    buildingValue *= GameCore::FixedPoint(5);
            }
            if (m_cityPlanner->GetWonderPreference(buildingType) == GameCore::AI::BuildingPreference(1))
                buildingValue *= GameCore::FixedPoint(2);
        }

        if (res.NeededDistrict == GameCore::DistrictTypes::NO_DISTRICT &&
            res.NeededBuilding == GameCore::BuildingTypes::NO_BUILDING && buildingValue > presentValue) {
            presentValue = buildingValue;
            best = buildingType;
        }
    }
    return best;
}

// Linux XP2 RVA 0x1fdbe10
void CityBuild::CheckForUnitOrBuilding() {
    if (m_eventTrees.get().at(1) != GameCore::INVALID_ID ||
        m_eventHandles.get().at(1).IsEmpty()) return;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    GameCore::FixedPoint bestBuildingValue(0);
    GameCore::FixedPoint bestUnitValue(0);
    GameCore::UnitTypes bestUnit = GetBestUnit(bestUnitValue, false, true);
    GameCore::BuildingTypes bestBuilding = GetBestBuilding(bestBuildingValue, false, false);

    GameCore::TechTypes technology = static_cast<GameCore::TechTypes>(-1);
    GameCore::CivicTypes civic = static_cast<GameCore::CivicTypes>(-1);
    if (bestBuilding != GameCore::BuildingTypes(-1) && bestBuildingValue >= bestUnitValue) {
        bestUnit = GameCore::UnitTypes(-1);
        bestUnitValue = ValueManager::INVALID_PV;
        const auto& definition = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(bestBuilding));
        if (!player.GetTechs().HasTechFor(bestBuilding))
            technology = GameCore::TechTypes(definition->GetPrereqTechReference()->GetCollectionIndex());
        if (!player.GetCulture().HasCivicsFor(bestBuilding))
            civic = GameCore::CivicTypes(definition->GetPrereqCivicReference()->GetCollectionIndex());
    } else if (bestUnit != GameCore::UnitTypes(-1)) {
        bestBuilding = GameCore::BuildingTypes(-1);
        bestBuildingValue = ValueManager::INVALID_PV;
        const auto& definition = Definitions::GetUnitDefinitions().At(static_cast<unsigned>(bestUnit));
        if (!player.GetTechs().HasTechFor(bestUnit))
            technology = GameCore::TechTypes(definition->GetPrereqTechReference()->GetCollectionIndex());
        if (!player.GetCulture().HasCivicsFor(bestUnit))
            civic = GameCore::CivicTypes(definition->GetPrereqCivicReference()->GetCollectionIndex());
    }
    if (bestUnit != GameCore::UnitTypes(-1) || bestBuilding != GameCore::BuildingTypes(-1)) {
        GameCore::AI::GameModifierAnalysis trigger;
        trigger.Unit1 = bestUnit;
        trigger.Building = bestBuilding;
        trigger.City = m_pCity;
        trigger.Civic = civic;
        trigger.Technology = technology;
        String::Basic cityName;
        cityName.Format("City %s", m_pCity->GetName());
        GameCore::AI::BehaviorTree::Manager& treeManager = player.GetBehaviorTreeManager();
        GameCore::AI::BehaviorTree::BehaviorTree* tree =
            treeManager.CreateOneUseBehaviorTree(m_eventHandles.get().at(1).c_str(), cityName.c_str());
        if (!tree) return;
        tree->AddToAiControl(player, m_priority.get());
        m_eventTrees.edit()[1] = tree->GetTreeId();
        tree->AssignTrigger(trigger);
    }
}

// Linux XP2 RVA 0x1fdcbe0
void CityBuild::CheckForWonder() {
    if (m_eventTrees.get().at(4) == GameCore::INVALID_ID && !m_eventHandles.get().at(4).IsEmpty()) {
        GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
        GameCore::BuildingTypes bestWonder = static_cast<GameCore::BuildingTypes>(-1);
        GameCore::PlotCoord wonderLocation;
        GameCore::FixedPoint curBestWonderValue(0);
        const auto& buildings = Definitions::GetBuildingDefinitions();
        for (uint bldg = 0; bldg < m_numBuildings.get(); ++bldg) {
            const GameCore::BuildingTypes building = GameCore::BuildingTypes(static_cast<int>(bldg));
            const GameCore::Definition::Building* definition = buildings.At(bldg);
            if (!definition->IsIsWonder()) continue;

            GameCore::FixedPoint bestValue = ValueManager::INVALID_PV;
            GameCore::PlotCoord bestLocation;
            const GameCore::FixedPoint* valueIt = m_buildingEvaluations.get().begin() + bldg;
            if (valueIt < m_buildingEvaluations.get().end()) {
                int evalIndex = 0;
                do {
                    if (*valueIt > bestValue) {
                        const GameCore::AI::CityPlotInfo& plotEval = m_plotEvaluations[evalIndex].GetEvaluation();
                        if (plotEval.Owned && plotEval.CanPlaceBuilding &&
                            !IsValidReservation(*plotEval.Reservation)) {
                            bestValue = *valueIt;
                            bestLocation = plotEval.Location;
                        }
                    }
                    ++evalIndex;
                    valueIt += m_numBuildings.get();
                } while (valueIt < m_buildingEvaluations.get().end());
            }

            if (bestValue >= curBestWonderValue) {
                if (m_cityPlanner->GetWonderPreference(building) == GameCore::AI::BuildingPreference(1)) {
                    bestWonder = building;
                    wonderLocation = bestLocation;
                    curBestWonderValue = bestValue;
                } else if (m_cityPlanner->GetWonderPreference(building) != GameCore::AI::BuildingPreference(-1)) {
                    if (bestValue > curBestWonderValue &&
                        !player.GetTargets().GetKnowledgeBase().IsAnyoneBuilding(building, true)) {
                        bestWonder = building;
                        wonderLocation = bestLocation;
                        curBestWonderValue = bestValue;
                    }
                }
            }
        }
        if (bestWonder == GameCore::BuildingTypes(-1)) return;

        GameCore::AI::GameModifierAnalysis trigger;
        trigger.Building = bestWonder;
        trigger.Plot = Context::Globals::GetMap()->GetPlot(wonderLocation);
        trigger.City = m_pCity;
        trigger.Count = curBestWonderValue.AsInt();
        const auto& prereqTech = buildings.At(static_cast<unsigned>(bestWonder))->GetPrereqTechReference();
        if (prereqTech && !player.GetTechs().HasTech(GameCore::TechTypes(prereqTech->GetCollectionIndex())))
            trigger.Technology = GameCore::TechTypes(prereqTech->GetCollectionIndex());
        const auto& prereqCivic = buildings.At(static_cast<unsigned>(bestWonder))->GetPrereqCivicReference();
        if (prereqCivic && !player.GetCulture().HasCivic(GameCore::CivicTypes(prereqCivic->GetCollectionIndex())))
            trigger.Civic = GameCore::CivicTypes(prereqCivic->GetCollectionIndex());

        String::BasicT<::Platform::StaticHeapAllocator<5, 0>, String::ASCII> cityName;
        cityName.Format("City %s", m_pCity->GetName());
        GameCore::AI::BehaviorTree::BehaviorTree* tree = player.GetBehaviorTreeManager().CreateOneUseBehaviorTree(
            m_eventHandles.get().at(4).c_str(), cityName.c_str());
        if (!tree) return;
        tree->AddToAiControl(player, m_priority.get());
        m_eventTrees.edit()[4] = tree->GetTreeId();
        tree->AssignTrigger(trigger);
    }
}

// Linux XP2 RVA 0x1fdf910
void CityBuild::GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore,
                                    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& buildUnitHash,
                                    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& unitStartingIndex,
                                    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& locations,
                                    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& improvementHashes,
                                    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    buildUnitHash.clear();
    unitStartingIndex.clear();
    locations.clear();
    improvementHashes.clear();
    scores.clear();

    const auto& improvements = Definitions::GetImprovementDefinitions();
    const uint numImprovements = improvements.GetCount();
    int currentStartIndex = 0;
    int currentMaxIndex = numBestImprovements;
    for (GameCore::Definition::Unit* const& unit : Definitions::GetUnitDefinitions()) {
        if (unit->GetBuildCharges() <= 0) continue;

        buildUnitHash.push_back(unit->GetUnitTypeHash());
        unitStartingIndex.push_back(currentStartIndex);
        const GameCore::UnitTypes builderType = GameCore::UnitTypes(unit->GetCollectionIndex());
        GameCore::FixedPoint currentMinScore = minScore;

        const GameCore::Map::Instance* const& map = Context::Globals::GetMap();
        const GameCore::Map::Improvement::Builder& builder = map->GetImprovementBuilder();
        const GameCore::PlayerTypes owner = m_pCity->GetOwner();
        const GameCore::Player::Techs& ownerTechs =
            GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetTechs();
        const GameCore::Player::Culture& ownerCulture =
            GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetCulture();

        // The caller supplies a positive limit for each builder type.
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
            if (!info.Owned || !info.CanBuildImprovement) continue;

            GameCore::FixedPoint bestCurrentScore(0);
            GameCore::ImprovementTypes bestImprovement = static_cast<GameCore::ImprovementTypes>(-1);
            const GameCore::Map::Plot::Instance* const mapPlot =
                Context::Globals::GetMap()->GetPlot(info.Location);
            for (uint i = 0; numImprovements > i; ++i) {
                const GameCore::ImprovementTypes improvement =
                    static_cast<GameCore::ImprovementTypes>(i);
                if (info.ImprovementPresentValue[i] > bestCurrentScore &&
                    builder.CanBuildImprovement(improvement, owner, builderType, true) &&
                    builder.CanHaveImprovement(mapPlot, improvement, owner, false) &&
                    ownerTechs.HasTechFor(improvement) && ownerCulture.HasCivicsFor(improvement)) {
                    bestCurrentScore = info.ImprovementPresentValue[i];
                    bestImprovement = improvement;
                }
            }
            if (bestImprovement == GameCore::ImprovementTypes(-1)) continue;
            if (bestCurrentScore <= currentMinScore ||
                (scores.size() < static_cast<unsigned>(currentMaxIndex) && bestCurrentScore > minScore)) continue;
            if (scores.size() < static_cast<unsigned>(currentMaxIndex)) {
                currentMinScore = scores.size() ? std::min(bestCurrentScore, currentMinScore)
                                                : bestCurrentScore;
                const GameCore::Map::Plot::Instance* const resultPlot =
                    map->GetPlot(evaluation.GetEvaluation().Location);
                locations.push_back(resultPlot->GetIndex());
                improvementHashes.push_back(Definitions::GetImprovementDefinitions().At(
                    static_cast<unsigned>(bestImprovement))->GetImprovementTypeHash());
                scores.push_back(bestCurrentScore.AsInt());
            } else if (bestCurrentScore > currentMinScore) {
                int* currentLowValue = std::min(&scores.at(currentStartIndex),
                                                &scores.at(currentMaxIndex - 1));
                int currentLowIndex = static_cast<int>(
                    std::distance(&scores.at(currentStartIndex), currentLowValue));
                const GameCore::Map::Plot::Instance* const resultPlot =
                    map->GetPlot(evaluation.GetEvaluation().Location);
                locations[currentStartIndex + currentLowIndex] = resultPlot->GetIndex();
                improvementHashes[currentStartIndex + currentLowIndex] =
                    Definitions::GetImprovementDefinitions().At(
                        static_cast<unsigned>(bestImprovement))->GetImprovementTypeHash();
                scores[currentStartIndex + currentLowIndex] = bestCurrentScore.AsInt();
                currentLowValue = std::min(&scores.at(currentStartIndex),
                                           &scores.at(currentMaxIndex - 1));
                currentMinScore = *currentLowValue;
            }

        }
        currentStartIndex = static_cast<int>(scores.size());
        currentMaxIndex = currentStartIndex + numBestImprovements;
    }
}

// Linux XP2 RVA 0x1fdfed0
void CityBuild::GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore,
                                  ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>& itemHashes,
                                  ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& scores) const {
    scores.clear();
    itemHashes.clear();
    enum ItemKind { unit, building, project, district };
    struct BuildRecommedation {
        int kind;
        int index;
        GameCore::FixedPoint score;
        // Linux XP2 RVA 0x1fe0b80
        BuildRecommedation(int itemKind, int itemIndex, GameCore::FixedPoint itemScore)
            : kind(itemKind), index(itemIndex), score(itemScore) {}
    };
    ::Types::Vector<BuildRecommedation, ::Types::LinearAlloc::Default<1, 0>> items;
    items.reserve(numItems);
    const GameCore::City::BuildQueue& queue = m_pCity->GetBuildQueue();
    GameCore::FixedPoint cutoff = minScore;
    // Linux XP2 RVA 0x1fe0520
    const auto offer = [&items, &cutoff, numItems](int kind, int index, GameCore::FixedPoint value) {
        auto* match = std::find_if(items.begin(), items.end(), [kind, index](const BuildRecommedation& item) {
            return item.kind == kind && item.index == index;
        });
        if (match != items.end()) {
            match->score = value < match->score ? match->score : value;
            cutoff = std::min_element(items.begin(), items.end(), [](const BuildRecommedation& a,
                                                                      const BuildRecommedation& b) {
                return a.score < b.score;
            })->score;
        } else if (items.size() < numItems && value >= cutoff) {
            if (items.size() == 0) cutoff = value;
            items.push_back(BuildRecommedation(kind, index, value));
            cutoff = std::min(value, cutoff);
        } else if (value > cutoff) {
            auto* replace = std::find_if(items.begin(), items.end(), [cutoff](const BuildRecommedation& item) {
                return item.score == cutoff;
            });
            if (replace == items.end()) return;
            replace->kind = kind;
            replace->index = index;
            replace->score = value;
            cutoff = std::min_element(items.begin(), items.end(), [](const BuildRecommedation& a,
                                                                      const BuildRecommedation& b) {
                return a.score < b.score;
            })->score;
        }
    };

    if (m_plotEvaluations[0].GetEvaluation().UnitPresentValue == nullptr) return;
    if (m_plotEvaluations.size()) {
        const GameCore::AI::CityPlotInfo& center = m_plotEvaluations[0].GetEvaluation();
        for (uint i = 0; i < Definitions::GetUnitDefinitions().GetCount(); ++i) {
            const GameCore::FixedPoint value = center.UnitPresentValue[i];
            if (value > cutoff && queue.CanTrain(GameCore::UnitTypes(i), false, nullptr,
                    GameCore::MilitaryFormationTypes(0), false, false)) offer(unit, static_cast<int>(i), value);
        }
        for (uint i = 0; i < Definitions::GetBuildingDefinitions().GetCount(); ++i) {
            const GameCore::FixedPoint value = center.BuildingAdjacencyBonuses[i];
            if (value > cutoff && queue.CanConstruct(GameCore::BuildingTypes(i), false,
                    GameCore::PlotCoord(), nullptr, false, false, false, false, false))
                offer(building, static_cast<int>(i), value);
        }
        for (uint i = 0; i < Definitions::GetProjectDefinitions().GetCount(); ++i) {
            const GameCore::FixedPoint value = center.ProjectPresentValue[i];
            if (value > cutoff && queue.CanAdvance(GameCore::ProjectTypes(i), false, nullptr, false))
                offer(project, static_cast<int>(i), value);
        }
    }
    for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
        const GameCore::AI::CityPlotInfo& info = evaluation.GetEvaluation();
        if (info.Location == m_pCity->GetLocation() || !info.Owned) continue;
        if (info.CanPlaceBuilding) {
            for (uint i = 0; i < Definitions::GetBuildingDefinitions().GetCount(); ++i) {
                const GameCore::FixedPoint value = info.BuildingAdjacencyBonuses[i];
                if (value > cutoff && queue.CanConstruct(GameCore::BuildingTypes(i), false,
                        info.Location, nullptr, false, false, false, false, false))
                    offer(building, static_cast<int>(i), value);
            }
        }
        if (info.CanBuildDistrict) {
            for (uint i = 0; i < Definitions::GetDistrictDefinitions().GetCount(); ++i) {
                const GameCore::FixedPoint value = info.DistrictPresentValue[i];
                if (value > cutoff && queue.CanZone(GameCore::DistrictTypes(i), false,
                        info.Location, nullptr)) offer(district, static_cast<int>(i), value);
            }
        }
    }
    ASL::StdLib::Sort::sort(items.begin(), items.end(), [](const BuildRecommedation& a, const BuildRecommedation& b) {
        return b.score < a.score;
    });
    for (const BuildRecommedation& item : items) {
        scores.push_back(item.score.AsInt());
        uint hash = 0;
        switch (item.kind) {
        case unit: hash = Definitions::GetUnitDefinitions().At(static_cast<unsigned>(item.index))->GetTypeHash(); break;
        case building: hash = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(item.index))->GetTypeHash(); break;
        case project: hash = Definitions::GetProjectDefinitions().At(static_cast<unsigned>(item.index))->GetTypeHash(); break;
        case district: hash = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(item.index))->GetTypeHash(); break;
        }
        itemHashes.push_back(hash);
    }
}

// Linux XP2 RVA 0x1fd3360
void CityBuild::Read(Serialization::IStream& stream) {
    uint version;
    stream >> version;
    GameCore::Player::ComponentID cityId;
    stream >> cityId;
    m_pCity = GameCore::City::CManager::EditCity(cityId);
    Initialize(m_pCity, true);

    stream >> m_cityId;
    Serialization::EnumFromStream(stream, m_playerOwner.edit());
    stream >> m_cityAiID;
    Serialization::ReadVersioned(stream, m_currentYields, version, 12, m_currentYields);
    Serialization::ReadVersioned(stream, m_currentBaseYields, version, 16, m_currentBaseYields);
    Serialization::ReadVersioned(stream, m_currentGpps, version, 13, m_currentGpps);
    stream >> m_bestImprovementToMake;
    stream >> m_cityThreat;
    Serialization::ReadVersioned(stream, m_underAttack, version, 10, false);
    Serialization::ReadVersioned(stream, m_desiredDefenders, version, 8, 0);
    Serialization::ReadVersioned(stream, m_defendersNeeded, version, 11, 0);
    stream >> m_reservations;
    stream >> m_eventTrees;
    stream >> m_managedWorkingContract;
    stream >> m_managedContracts;
    Serialization::ReadVersioned(stream, m_doneOffTurn.edit(), version, 5, false);
    Serialization::ReadVersioned(stream, m_bestPlotToClear.edit(), version, 5, GameCore::PlotCoord());
    Serialization::ReadVersioned(stream, m_bestPlotToBuy.edit(), version, 6, GameCore::PlotCoord());
    stream >> m_foodLossAmounts;
    stream >> m_foodLossTurns;
    stream >> m_foodLossPopulations;
    stream >> m_cityUnitEfficiencies;
    stream >> m_cityTrade;
    Serialization::ReadVersioned(stream, m_yieldPreferences.edit(), version, 4,
        ::Types::Vector<GameCore::FixedPoint, ::Types::LinearAlloc::Default<1, 0>>());

    if (version <= 6) {
        uint vectorSize = static_cast<uint>(m_buildingEvaluations.get().size());
        stream >> m_buildingEvaluations;
        m_buildingEvaluations.edit().resize(vectorSize);
        vectorSize = static_cast<uint>(m_districtEvaluations.get().size());
        stream >> m_districtEvaluations;
        m_districtEvaluations.edit().resize(vectorSize);
        vectorSize = static_cast<uint>(m_improvementEvaluations.get().size());
        stream >> m_improvementEvaluations;
        m_improvementEvaluations.edit().resize(vectorSize);
        vectorSize = static_cast<uint>(m_unitEvaluations.get().size());
        stream >> m_unitEvaluations;
        m_unitEvaluations.edit().resize(vectorSize);
        if (m_pCity->GetLocation().IsValid()) InitializePlotAnalyzers();
    }
    Serialization::ReadVersioned(stream, m_plotEvaluations, version, 9, m_plotEvaluations);
    if (version >= 9 && m_pCity->GetLocation().IsValid()) InitializePlotAnalyzers();

    int numPlots = 0;
    Serialization::ReadVersioned(stream, numPlots, version, 7, numPlots);
    for (int i = 0; i < numPlots; ++i) {
        Serialization::ReadIndexHashArrayVersioned(stream,
            &m_buildingEvaluations.edit().at(i * Definitions::GetBuildingDefinitions().GetCount()),
            Definitions::GetBuildingDefinitions(),
            version, 7, GameCore::FixedPoint(0));
        Serialization::ReadIndexHashArrayVersioned(stream,
            &m_districtEvaluations.edit().at(i * Definitions::GetDistrictDefinitions().GetCount()),
            Definitions::GetDistrictDefinitions(),
            version, 7, GameCore::FixedPoint(0));
        Serialization::ReadIndexHashArrayVersioned(stream,
            &m_improvementEvaluations.edit().at(i * Definitions::GetImprovementDefinitions().GetCount()),
            Definitions::GetImprovementDefinitions(),
            version, 7, GameCore::FixedPoint(0));
    }
    Serialization::ReadIndexHashArrayVersioned(stream, m_unitEvaluations.edit().data(),
        Definitions::GetUnitDefinitions(), version, 7, GameCore::FixedPoint(0));
    Serialization::ReadIndexHashArrayVersioned(stream, m_cachedUnitEvaluations.edit().data(),
        Definitions::GetUnitDefinitions(), version, 17, GameCore::FixedPoint(0));
    Serialization::ReadIndexHashArrayVersioned(stream, m_projectEvaluations.edit().data(),
        Definitions::GetProjectDefinitions(), version, 3, GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_powerSurplus, version, 14, GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_defaultBuildPresentValue, version, 15,
                                 GameCore::FixedPoint(0));
    Serialization::ReadIndexHashArrayVersioned(stream, m_unimprovedResources.edit().data(),
        Definitions::GetResourceDefinitions(), version, 2, 0);

    m_threadedEvaluator.MarkUpdated();
    m_pCity->SetCityBuildAI(this);
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x1fd6e80
CityBuild::~CityBuild() {
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    player.GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
    player.GetSignals().OnStartDistrictConstruction.Unsubscribe(m_districtStartedSignal);
    auto& gameSignals = Context::Globals::GetGame()->GetSignals();
    gameSignals.OnWonderStarted.Unsubscribe(m_buildingStartedSignal);
    gameSignals.OnTradeRouteStarted.Unsubscribe(m_tradeRouteStartedCallback);
    gameSignals.OnTradeRouteEnded.Unsubscribe(m_tradeRouteEndedCallback);
    GameCore::AI::BehaviorTree::Manager& treeManager = player.GetBehaviorTreeManager();
    for (uint& treeId : m_eventTrees.edit()) {
        if (treeId != GameCore::INVALID_ID && treeManager.FindById(treeId))
            treeManager.DestroyTree(treeId, GameCore::INVALID_ID);
    }
    if (m_managedWorkingContract.get().get() != nullptr &&
        !Context::Globals::IsShuttingDown())
        m_managedWorkingContract.edit()->FailContract();
    m_eventHandles.edit().clear();
}

// Linux XP2 RVA 0x1fdab40
void CityBuild::UpdateBuildQueueForThreat() {
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_pCity->GetOwner());
    bool onWarFooting = player.GetMilitaryAI().IsOnWarFooting();
    bool mustClearQueue = false;

    if (onWarFooting || (IsUnderThreat() &&
        (m_pCity->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 ||
         m_underAttack.get()))) {
        if (m_managedWorkingContract.get().get() != nullptr) {
            const GameCore::AI::Control::UnitRequestContract* contract =
                m_managedWorkingContract.get().As<GameCore::AI::Control::UnitRequestContract>();
            if (contract->GetUnit() != GameCore::UnitTypes(-1) &&
                (!Definitions::GetUnitDefinitions().At(
                     static_cast<unsigned>(contract->GetUnit()))->GetCombat() ||
                 Definitions::GetUnitDefinitions().At(
                     static_cast<unsigned>(contract->GetUnit()))->GetBombard() > 0)) {
                m_managedWorkingContract.edit()->CancelContract();
                mustClearQueue = true;
            } else if (contract->GetBuilding() != GameCore::BuildingTypes(-1) &&
                Definitions::GetBuildingDefinitions().At(
                    static_cast<unsigned>(contract->GetBuilding()))->GetDefenseModifier() == 0) {
                m_managedWorkingContract.edit()->CancelContract();
                mustClearQueue = true;
            } else if (contract->GetDistrict() != GameCore::DistrictTypes(-1)) {
                if (!Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned>(contract->GetDistrict()))->GetHitPoints().IsValid() ||
                    Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned>(contract->GetDistrict()))->GetHitPoints().Get() == 0) {
                    m_managedWorkingContract.edit()->CancelContract();
                    mustClearQueue = true;
                }
            }
        } else {
            const GameCore::UnitTypes unit = m_pCity->GetBuildQueue().GetCurrentProductionUnit();
            const GameCore::BuildingTypes building =
                m_pCity->GetBuildQueue().GetCurrentProductionBuilding();
            const GameCore::DistrictTypes district = m_pCity->GetBuildQueue().GetCurrentProductionDistrict();
            if (unit != GameCore::UnitTypes(-1) &&
                (!Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unit))->GetCombat() ||
                 Definitions::GetUnitDefinitions().At(static_cast<unsigned>(unit))->GetBombard() > 0)) {
                mustClearQueue = true;
            } else if (building != GameCore::BuildingTypes(-1) &&
                       Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building))->GetDefenseModifier() == 0) {
                mustClearQueue = true;
            } else if (district != GameCore::DistrictTypes(-1) &&
                       (!Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district))->GetHitPoints().IsValid() ||
                        Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district))->GetHitPoints().Get() == 0)) {
                mustClearQueue = true;
            } else if (m_pCity->GetBuildQueue().GetCurrentProductionProject() != GameCore::ProjectTypes(-1)) {
                mustClearQueue = true;
            }
        }
    }

    GameCore::FixedPoint currentBuildValue(0);
    if (m_managedWorkingContract.get() != nullptr)
        currentBuildValue = m_managedWorkingContract.get()->GetPresentValue();
    if (m_pCity->GetBuildQueue().GetCurrentProductionUnit() != GameCore::UnitTypes(-1)) {
        currentBuildValue = std::max(currentBuildValue, PresentValueOf(
            m_pCity->GetBuildQueue().GetCurrentProductionUnit()));
        if (m_managedWorkingContract.get() == nullptr) {
            const GameCore::Definition::PseudoYield* const& pseudoYield =
                Definitions::GetUnitDefinitions().At(static_cast<unsigned>(
                    m_pCity->GetBuildQueue().GetCurrentProductionUnit()))->GetPseudoYieldReference();
            if (!pseudoYield || pseudoYield->GetCollectionIndex() ==
                static_cast<uint32_t>(GameCore::PSEUDOYIELD_UNIT_COMBAT)) return;
        }
    } else if (m_pCity->GetBuildQueue().GetCurrentProductionBuilding() != GameCore::BuildingTypes(-1)) {
        const auto building = m_pCity->GetBuildQueue().GetCurrentProductionBuilding();
        currentBuildValue = std::max(currentBuildValue, PresentValueOf(building, nullptr));
    } else if (m_pCity->GetBuildQueue().GetCurrentProductionDistrict() != GameCore::DistrictTypes(-1)) {
        const auto district = m_pCity->GetBuildQueue().GetCurrentProductionDistrict();
        currentBuildValue = std::max(currentBuildValue, PresentValueOf(district,
            Context::Globals::GetMap()->GetPlot(m_pCity->GetBuildQueue().GetZoningPlot(district))));
    } else if (m_pCity->GetBuildQueue().GetCurrentProductionProject() != GameCore::ProjectTypes(-1)) {
        const auto project = m_pCity->GetBuildQueue().GetCurrentProductionProject();
        currentBuildValue = std::max(currentBuildValue, PresentValueOf(project));
    }
    if (m_pCity->GetBuildQueue().IsEmpty()) return;

    const GameCore::FixedPoint neededValueToClearQueue = currentBuildValue +
        std::max(currentBuildValue, GameCore::FixedPoint(Context::Globals::GetParameters()->AI_CURRENT_TASK_BIAS()));
    for (const GameCore::AI::Control::Handle& contract : m_managedContracts.get()) {
        if (contract.get() != nullptr && contract->GetProgress() ==
                GameCore::AI::Control::Contract::ContractProgress::CP_ACCEPTED &&
            contract->GetPresentValue() >= neededValueToClearQueue) {
            mustClearQueue = true;
            break;
        }
    }
    if (!mustClearQueue) {
        GameCore::FixedPoint bestValue;
        (void)GetBestBuilding(bestValue, true, false);
        if (bestValue >= neededValueToClearQueue) {
            mustClearQueue = true;
        } else {
            (void)GetBestUnit(bestValue, true, true);
            if (bestValue > neededValueToClearQueue) mustClearQueue = true;
        }
    }
    if (!mustClearQueue || !IsUnderThreat() ||
        (m_pCity->GetDistrict().GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0 &&
         !m_underAttack.get())) return;

    if (m_managedWorkingContract.get() != nullptr)
        m_managedWorkingContract.edit()->FailContract();
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_CITY_BUILD_LOGGING);
    if (log) {
        const char* cityName = m_pCity->GetName();
        log->Message("%d, %d, %s, Canceling current build, OLD VALUE %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(), cityName,
            currentBuildValue.AsFloat());
    }
    m_pCity->EditBuildQueue().RemoveAll();
}

// Linux XP2 RVA 0x1fe0830
bool CityBuild::DesiresGarrison(const GameCore::Unit::Instance* unit) const {
    return (m_pCity->IsOccupied(false) || m_desiredDefenders.get() > 2 ||
            m_pCity->GetCulturalIdentity().GetLastLoyaltyChnage() < GameCore::FixedPoint(0)) &&
           (!m_pCity->GetDistrict().HasGarrisonedUnit() ||
            m_pCity->GetDistrict().GetGarrisonedUnit() == unit);
}

// Linux XP2 RVA 0x1fd9060
void CityBuild::LogAnalyzedPlots() {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885acu);
    if (!log) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const char* name = m_pCity->GetName();
    log->Message("--------------");
    log->Message("%d, %d, %s, PLOT ANALYSIS LOG", Context::Globals::GetGame()->GetCurrentGameTurn(), m_pCity->GetOwner(),
                 name);
    for (const auto& plot : m_plotEvaluations) {
        const auto& info = plot.GetEvaluation();
        if (!info.Location.IsValid()) continue;
        log->Message("%d,%d,,%d %d, %s, %s, %s, %s", turn, m_pCity->GetOwner(), info.Location.x, info.Location.y,
                     info.Owned ? "OWNED" : "Unowned", info.Worked ? "WORKED" : "Unworked",
                     info.Feature != FeatureTypes::NO_FEATURE
                         ? Definitions::GetFeatureDefinitions().At(uint(info.Feature))->GetFeatureType()
                         : "No feature",
                     info.Resource != ResourceTypes::NO_RESOURCE
                         ? Definitions::GetResourceDefinitions().At(uint(info.Resource))->GetResourceType()
                         : "No resource");
        ::String::Basic line("");
        ::String::Basic value;
        for (uint i = 0; i < Definitions::GetDistrictDefinitions().GetCount(); ++i) {
            value.Format("%4.2f, ", info.DistrictPresentValue[i].AsFloat());
            line += value;
        }
        log->Message(",,,DISTRICTS, %s, ", line.c_str());
        line = "";
        for (uint i = 0; i < Definitions::GetImprovementDefinitions().GetCount(); ++i) {
            value.Format("%4.2f, ", info.ImprovementPresentValue[i].AsFloat());
            line += value;
        }
        log->Message(",,,IMPROVEMENTS, %s, ", line.c_str());
        line = "";
        for (uint i = 0; i < Definitions::GetBuildingDefinitions().GetCount(); ++i) {
            value.Format("%4.2f, ", info.BuildingAdjacencyBonuses[i].AsFloat());
            line += value;
        }
        log->Message(",,,BUILDINGS, %s, ", line.c_str());
        line = "";
        if (info.UnitPresentValue) {
            for (uint i = 0; i < Definitions::GetUnitDefinitions().GetCount(); ++i) {
                value.Format("%4.2f, ", info.UnitPresentValue[i].AsFloat());
                line += value;
            }
            log->Message(",,,UNITS, %s, ", line.c_str());
        }
        line = "";
        if (info.ProjectPresentValue) {
            for (uint i = 0; i < Definitions::GetProjectDefinitions().GetCount(); ++i) {
                value.Format("%4.2f, ", info.ProjectPresentValue[i].AsFloat());
                line += value;
            }
            log->Message(",,,PROJECTS, %s, ", line.c_str());
        }
    }
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

// Linux XP2 RVA 0x1fd3b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlotReservationInfo & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("Control %d Value %3.1f, Tag %d", readFrom.Controller, readFrom.Value.AsFloat(), readFrom.Tag);
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x1fd2c80
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlotReservationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.Controller;
    stream << value.Value;
    stream << value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2cd0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlotReservationInfo& value) {
    int version;
    stream >> version;
    stream >> value.Controller;
    stream >> value.Value;
    stream >> value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2f90
OStream& operator<<(OStream& stream, const GameCore::AI::CityBuild& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fd3340
IStream& operator>>(IStream& stream, GameCore::AI::CityBuild& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x1fd3bb0
CityEvaluationJob::CityEvaluationJob() : m_evaluations(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x1fd3be0
void CityEvaluationJob::Initialize(
    ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluations) {
    m_evaluations = &evaluations;
}

// Linux XP2 RVA 0x1fd5a60
void CityPlotEvaluation::FindNeighbors(
    const ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluators) {
    const auto * map = Context::Globals::GetMap();
    int curNeighbor = 0;
    // Linux XP2 RVA 0x1fe0e90
    auto setNeighbors = [this, &curNeighbor, &evaluators](const Map::Plot::Instance * plot) {
        CityPlotEvaluation * const self = this;
        if (plot->GetLocation() == self->m_plot) return;
        const auto * const pEvaluators = &evaluators;
        auto it = pEvaluators->begin();
        const auto end = pEvaluators->end();
        for (; it != end; ++it) {
            if (it->GetEvaluation().Location == plot->GetLocation()) break;
        }
        if (it == end) {
            self->m_evaluation.Neighbors[curNeighbor++] = -1;
        } else {
            self->m_evaluation.Neighbors[curNeighbor++] = static_cast<short>(it - evaluators.data());
        }
    };
    map->IterateNeighbors(m_evaluation.Location, 1, setNeighbors);
}

// Linux XP2 RVA 0x1fd5b30
FixedPoint CityPlotEvaluation::BestNetPresentValue(
    int, ImprovementTypes & bestImprovement, bool & needsClearing) const {
    bestImprovement = static_cast<ImprovementTypes>(-1);
    needsClearing = false;
    FixedPoint presentValue = ValueManager::INVALID_PV;
    const auto * plot = Context::Globals::GetMap()->GetPlot(m_plot);
    if (m_evaluation.CanBuildImprovement) {
        const int numImprovements = Definitions::GetImprovementDefinitions().GetCount();
        for (int improvement = 0; improvement < numImprovements; ++improvement) {
            const FixedPoint netValue = m_evaluation.ImprovementPresentValue[improvement];
            if (netValue >= FixedPoint(0) && netValue > presentValue) {
                bestImprovement = static_cast<ImprovementTypes>(improvement);
                presentValue = netValue;
            }
        }
    }
    const auto & builder = Context::Globals::GetMap()->GetImprovementBuilder();
    const int improvement = static_cast<int>(bestImprovement);
    if (improvement != -1 && !builder.CanHaveImprovement(
            plot, bestImprovement, plot->GetOwner(), false))
        needsClearing = true;
    return presentValue;
}

// Linux XP2 RVA 0x1fd7b60
void CityBuild::InitializeArchive() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_syncArchive.getHeader().SetPriority(6);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fde5b0
void GameCore::AI::CityBuild::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fdf520
bool CityBuild::IsReserved(const GameCore::PlotCoord& location) const {
    const GameCore::Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(location);
    if (plot && plot->GetCityAttributes().GetOwningCity().GetID() == m_pCity->GetID()) {
        for (const GameCore::AI::CityPlotEvaluation& evaluation : m_plotEvaluations) {
            if (evaluation.GetEvaluation().Location == location)
                return IsValidReservation(*evaluation.GetEvaluation().Reservation);
        }
    }
    return true;
}

} // namespace GameCore::AI
