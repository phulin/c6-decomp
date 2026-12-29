#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x286e7b0
OStream& operator<<(OStream& stream, const GameCore::City::Citizens& value) {
    stream << CurrentVersion;

    WriteArray(stream, &value.m_aiWorkingPlot.front(), value.m_aiWorkingPlot.size());
    WriteArray(stream, &value.m_aiForcedWorkingPlot.front(), value.m_aiForcedWorkingPlot.size());
    WriteIndexHashArray(stream, value.m_favoredYields.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_disfavoredYields.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iNumUnassignedCitizens;
    stream << value.m_iNumCitizensWorkingPlots;
    stream << value.m_forceUpdatePlotAppeal;
    return stream;
}

// Linux XP2 RVA 0x286e890
IStream& operator>>(IStream& stream, GameCore::City::Citizens& value) {
    int version;
    stream >> version;

    ReadArray(stream, &value.m_aiWorkingPlot.front(), value.m_aiWorkingPlot.size());
    ReadArray(stream, &value.m_aiForcedWorkingPlot.front(), value.m_aiForcedWorkingPlot.size());
    ReadIndexHashArray(stream, value.m_favoredYields.data(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.m_disfavoredYields.data(),
                       GameCore::Definitions::GetYieldDefinitions());
    stream >> value.m_iNumUnassignedCitizens;
    stream >> value.m_iNumCitizensWorkingPlots;
    ReadVersioned(stream, value.m_forceUpdatePlotAppeal, version, 2, true);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

struct SimpleScoring {
    const GameCore::Map::Plot::Instance * Plot;
    int NumFood;
    int NumDesiredYields;
    int NumOtherYields;
    // XP2 declaration 0x28710a0
    SimpleScoring();
    // XP2 declaration 0x286fb70
    GameCore::City::SimpleScoring operator+(const GameCore::City::SimpleScoring & rhs) const;
    // XP2 declaration 0x286fbb0
    bool operator>(const GameCore::City::SimpleScoring & rhs) const;
    // XP2 declaration 0x286fbd0
    void Initialize(const GameCore::Map::Plot::Instance * plot, const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & favoredYields, const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & disfavoredYields);
};

// Linux XP2 RVA 0x28710a0
inline SimpleScoring::SimpleScoring()
    : Plot(nullptr), NumFood(0), NumDesiredYields(0), NumOtherYields(0) {}

inline GameCore::City::SimpleScoring SimpleScoring::operator+(
    const GameCore::City::SimpleScoring& rhs) const {
    SimpleScoring newScore;
    newScore.NumFood = NumFood + rhs.NumFood;
    newScore.NumDesiredYields = NumDesiredYields + rhs.NumDesiredYields;
    newScore.NumOtherYields = NumOtherYields + rhs.NumOtherYields;
    return newScore;
}
}
namespace GameCore::City {
inline bool SimpleScoring::operator>(const GameCore::City::SimpleScoring& rhs) const {
    if (NumDesiredYields != rhs.NumDesiredYields)
        return NumDesiredYields > rhs.NumDesiredYields;
    return NumOtherYields > rhs.NumOtherYields;
}
}

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"

#include <algorithm>

namespace GameCore {
extern int NUM_YIELD_TYPES;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::City {

// Linux XP2 RVA 0x286e990
Citizens::Citizens()
    : m_iNumUnassignedCitizens(0), m_iNumCitizensWorkingPlots(0), m_forceUpdatePlotAppeal(false) {
    Initialize(nullptr);
}

// Linux XP2 RVA 0x286ea40
void Citizens::Initialize(GameCore::City::Instance* pCity) {
    m_pCity = pCity;
    const auto numPlots = CityHexspace::GetNumPlots();
    m_aiWorkingPlot.clear();
    m_aiWorkingPlot.resize(numPlots, 0);
    m_aiForcedWorkingPlot.clear();
    m_aiForcedWorkingPlot.resize(numPlots, 0);
    m_iNumUnassignedCitizens = 0;
    m_forceUpdatePlotAppeal = false;
    m_iNumCitizensWorkingPlots = 0;
    m_favoredYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount(), false);
    m_disfavoredYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount(), false);
}

// Linux XP2 RVA 0x286eb60
void Citizens::InitializePostLoad() {
    if (!m_forceUpdatePlotAppeal) return;
    m_forceUpdatePlotAppeal = false;
    for (int i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        auto* plot = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), i);
        if (plot) {
            GameCore::Rules::Appeal::Get().Update(plot);
        }
    }
}

// Linux XP2 RVA 0x286ecc0
void Citizens::ReallocateCitizens() {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> previous(m_aiWorkingPlot);
    RemoveAllCitizenWorkers(false);
    TryAssignAllWorkers(false);
    for (int i = 0; i < previous.size(); ++i) {
        SendPlotIndexWorkerChange(static_cast<int>(i), previous[i]);
    }
}

// Linux XP2 RVA 0x286ed80
void Citizens::RemoveAllCitizenWorkers(bool sendEvents) {
    m_iNumUnassignedCitizens = m_pCity->GetPopulation();
    for (int i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
        if (m_aiForcedWorkingPlot[i] > 0) m_iNumUnassignedCitizens -= m_aiForcedWorkingPlot[i];
    }
    m_iNumCitizensWorkingPlots = 0;

    for (uint i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
        if (m_aiForcedWorkingPlot[i] <= 0) continue;
        const GameCore::Map::Plot::Instance* const plot =
            CityHexspace::GetPlotFromCityIndex(m_pCity.get(), static_cast<int>(i));
        if (!plot) continue;
        if (static_cast<int>(GetPlotWorkerCapacity(plot)) < m_aiForcedWorkingPlot[i]) {
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            const int iNumToRemove = m_aiForcedWorkingPlot[i] - static_cast<int>(GetPlotWorkerCapacity(plot));
            m_aiForcedWorkingPlot[i] -= iNumToRemove;
            m_iNumUnassignedCitizens += iNumToRemove;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
        }
    }

    if (m_iNumUnassignedCitizens < 0) {
        for (uint i = 0; i < m_aiForcedWorkingPlot.size(); ++i) {
            if (m_aiForcedWorkingPlot[i] <= 0) continue;
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            int& forcedWorkers = m_aiForcedWorkingPlot[i];
            int iNumToRemove = -m_iNumUnassignedCitizens;
            if (forcedWorkers < iNumToRemove) iNumToRemove = m_aiForcedWorkingPlot[i];
            m_aiForcedWorkingPlot[i] -= iNumToRemove;
            m_iNumUnassignedCitizens += iNumToRemove;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
            if (m_iNumUnassignedCitizens <= 0) break;
        }
        if (m_iNumUnassignedCitizens != 0) m_iNumUnassignedCitizens = 0;
    }

    for (uint i = 0; i < m_aiWorkingPlot.size(); ++i) {
        if (m_aiWorkingPlot[i] > 0 || (i == 0 && m_aiWorkingPlot[i] != 1)) {
            const int iPrevWorkers = GetPlotIndexWorkers(static_cast<int>(i));
            m_aiWorkingPlot[i] = i == 0 ? 1 : 0;
            if (sendEvents) SendPlotIndexWorkerChange(static_cast<int>(i), iPrevWorkers);
        }
    }
}

// Linux XP2 RVA 0x286f050
bool Citizens::TryAssignAllWorkers(bool sendEvents) {
    int foodNeeded = -GetCity().GetGrowth().GetFoodSurplus().AsInt();
    if (foodNeeded < 0) foodNeeded = 0;
    ::Types::Vector<SimpleScoring, ::Types::LinearAlloc::Default<1, 0>> availablePlots;
    GameCore::Player::CityID kCityID = GetCity().GetComponentID();
    const auto fnPlotEnum = [kCityID](const GameCore::Map::Plot::Instance* adjacent) {
        return adjacent->GetCityAttributes().GetOwningCity() != kCityID;
    };
    GameCore::Map::Plot::Instance* loopPlot;
    for (uint i = 0; i < CityHexspace::GetNumPlots(); ++i) {
        loopPlot = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), i);
        GameCore::Rules::Appeal::Get().UpdateAndTestAdjacent(loopPlot, fnPlotEnum);
        if (CanWork(loopPlot)) {
            SimpleScoring plotScore;
            plotScore.Initialize(loopPlot, m_favoredYields, m_disfavoredYields);
            int capacityAvailable = static_cast<int>(GetPlotWorkerCapacity(loopPlot))
                - GetPlotWorkers(loopPlot) - GetPlotForcedWorkers(loopPlot);
            for (int slot = 0; slot < capacityAvailable; ++slot) availablePlots.push_back(plotScore);
        }
    }
    if (availablePlots.size() != 0) {
        SimpleScoring* lastWorkerSpot = GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            availablePlots.begin(), availablePlots.end(), m_iNumUnassignedCitizens,
            // Linux XP2 RVA 0x2870430
            [foodNeeded](const SimpleScoring& trial, const SimpleScoring& incumbent) {
                return (incumbent.NumFood < foodNeeded && trial.NumFood >= foodNeeded)
                    || trial > incumbent;
            });
        for (SimpleScoring* worker = availablePlots.begin(); worker != lastWorkerSpot; ++worker) {
            const GameCore::Map::Plot::Instance* const& plot = worker->Plot;
            AssignCitizenToWorkPlot(plot, true, sendEvents);
        }
    }
    return true;
}

// Linux XP2 RVA 0x286f2b0
void Citizens::SendPlotIndexWorkerChange(int index, int previousWorkers) const {
    const int iCurrentWorkers = GetPlotIndexWorkers(index);
    if (iCurrentWorkers == previousWorkers) return;
    const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), index);
    if (!pPlot) return;
    GameCore::Reporting::Event::Send(0x67001fe1,
        m_pCity->GetComponentID(), pPlot->GetLocation(), iCurrentWorkers, 0);
    if (pPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT
        && pPlot->GetImprovementOwner() == m_pCity->GetOwner()) {
        if (iCurrentWorkers == 0)
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x30ae2a3d, 0xb973bf06), pPlot->GetLocation());
        else if (previousWorkers == 0)
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x30ae2a3d, 0x6461324a), pPlot->GetLocation());
    }
}

// Linux XP2 RVA 0x286f4e0
int Citizens::GetPlotForcedWorkers(const GameCore::Map::Plot::Instance* pPlot) const {
    const int index = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    if (index >= 0) {
        if (index < static_cast<int>(m_aiForcedWorkingPlot.size())) return m_aiForcedWorkingPlot[index];
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x286f530
void Citizens::ForceWorkerToPlot(const GameCore::Map::Plot::Instance* pPlot) {
    int maxPop = m_pCity->GetPopulation();
    int iIndex = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    const GameCore::Map::Plot::Instance* loopPlot;
    for (uint i = 0; i < CityHexspace::GetNumPlots() && maxPop > 0; ++i) {
        loopPlot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (loopPlot) {
            int forcedWorkersOnOtherPlot = (static_cast<int>(i) == iIndex) ? 0 : GetPlotForcedWorkers(loopPlot);
            maxPop -= forcedWorkersOnOtherPlot;
        }
    }
    const bool hasPopulation = maxPop > 0;
    if (iIndex < 0 || !hasPopulation || iIndex >= static_cast<int>(m_aiForcedWorkingPlot.size())) return;
    const int iForcedWorkersHere = GetPlotForcedWorkers(pPlot);
    const int capacity = static_cast<int>(GetPlotWorkerCapacity(pPlot));
    const int iPrevWorkers = GetPlotIndexWorkers(iIndex);
    int& forcedWorkers = m_aiForcedWorkingPlot[iIndex];
    ++forcedWorkers;
    if (iForcedWorkersHere >= capacity || maxPop <= iForcedWorkersHere) forcedWorkers = 0;
    SendPlotIndexWorkerChange(iIndex, iPrevWorkers);
    ReallocateCitizens();
}

// Linux XP2 RVA 0x286f660
uint Citizens::GetPlotWorkerCapacity(const GameCore::Map::Plot::Instance* pPlot) const {
    int capacity = 0;
    if (!pPlot) return capacity;
    if (pPlot->GetLocation() == GetCity().GetLocation()) return capacity;
    if (GameCore::Map::GetInstance().GetCityPlots().GetWorkingCity(pPlot->GetLocation()) != m_pCity.get()) return capacity;
    if (pPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) return capacity;
    if (pPlot->IsImpassable()) {
        if (pPlot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return capacity;
        const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(pPlot->GetOwner());
        if (!kPlayer.GetTerrainWorkImpassable(pPlot->GetTerrainType())) return capacity;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pPlot->GetIndex())
        && !GameCore::Rules::Players::Get().IsAllowedToWorkFallout(pPlot->GetOwner(), pPlot->GetIndex())) return capacity;
    bool bHasYield = false;
    for (int i = 0; i < GameCore::NUM_YIELD_TYPES && !bHasYield; ++i) {
        if (pPlot->GetYield(static_cast<GameCore::YieldTypes>(i), GetCity().GetOwner(), false) > 0) bHasYield = true;
    }
    if (!bHasYield) return capacity;
    const auto& improvementRef = GameCore::Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned int>(pPlot->GetImprovementType()));
    if (improvementRef && !improvementRef->IsWorkable()) return capacity;
    if (pPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
        if (!pPlot->GetCityAttributes().IsDistrictComplete()) return capacity;
        const GameCore::District::Instance* pkDistrict = m_pCity->GetDistricts().GetDistrictAt(pPlot->GetLocation());
        if (pkDistrict && pkDistrict->IsPillaged()) return capacity;
        const auto& districtRef = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned int>(pPlot->GetCityAttributes().GetDistrictType()));
        if (districtRef && districtRef->GetCitizenSlots().IsValid()) {
            capacity = districtRef->GetCitizenSlots().Get();
        }
        ::Types::Vector<GameCore::BuildingTypes,
            ::Types::LinearAlloc::DefaultInline<GameCore::BuildingTypes, 3, 1, 0>> districtBuildings;
        GetCity().GetBuildings().GetBuildingsAtLocation(pPlot->GetIndex(), districtBuildings);
        for (const GameCore::BuildingTypes buildingType : districtBuildings) {
            if (GetCity().GetBuildings().IsPillaged(buildingType)) continue;
            const auto& buildingRef = GameCore::Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned int>(buildingType));
            if (buildingRef && buildingRef->GetCitizenSlots().IsValid()) {
                capacity += buildingRef->GetCitizenSlots().Get();
            }
        }
        return static_cast<uint>(capacity);
    }
    return GameCore::Context::Globals::GetParameters()->CITY_NORMAL_PLOT_WORKER_CAPACITY();
}

// Linux XP2 RVA 0x286fa30
void Citizens::SetFavoredYield(GameCore::YieldTypes yield, bool favored) {
    m_favoredYields[static_cast<std::uint64_t>(yield)] = favored;
    ReallocateCitizens();
    GameCore::Reporting::Event::Send(
        0xe808a01e, GetCity().GetComponentID());
}

// Linux XP2 RVA 0x286fa90
void Citizens::SetDisfavoredYield(GameCore::YieldTypes yield, bool disfavored) {
    m_disfavoredYields[static_cast<std::uint64_t>(yield)] = disfavored;
    ReallocateCitizens();
    GameCore::Reporting::Event::Send(
        0xe808a01e, GetCity().GetComponentID());
}

// Linux XP2 RVA 0x286faf0
bool Citizens::IsYieldFavored(GameCore::YieldTypes yield) const {
    return m_favoredYields[static_cast<std::uint64_t>(yield)];
}

// Linux XP2 RVA 0x286fb10
bool Citizens::IsYieldDisfavored(GameCore::YieldTypes yield) const {
    return m_disfavoredYields[static_cast<std::uint64_t>(yield)];
}

// Linux XP2 RVA 0x286ed70
void Citizens::AssignCitizens() {
    ReallocateCitizens();
}

// Linux XP2 RVA 0x286fb30
void Citizens::ChangeNumCitizens(int change) {
    m_iNumUnassignedCitizens += change;
    if (m_iNumUnassignedCitizens < 0)
        ReallocateCitizens();
    else
        TryAssignAllWorkers(true);
}

// Linux XP2 RVA 0x286f3e0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kLocation) const {
    return GetPlotWorkers(kLocation) > 0;
}

// Linux XP2 RVA 0x286f450
int Citizens::GetPlotWorkers(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotIndexWorkers(CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot));
}

// Linux XP2 RVA 0x286fb50
bool Citizens::CanWork(const GameCore::Map::Plot::Instance * pPlot) const {
    return pPlot && GetPlotWorkerCapacity(pPlot) != 0;
}

// Linux XP2 RVA 0x286ebc0
void Citizens::DoFoundCity() {
    if (auto* center = CityHexspace::EditPlotFromCityIndex(m_pCity.get(), 0)) {
        AssignCitizenToWorkPlot(center, false, true);
        ReallocateCitizens();
    }
}

// Linux XP2 RVA 0x286f480
int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= int(m_aiWorkingPlot.size())) return 0;
    return m_aiWorkingPlot[iCityPlotIndex] + m_aiForcedWorkingPlot[iCityPlotIndex];
}

// Linux XP2 RVA 0x286fbd0
void SimpleScoring::Initialize(
    const GameCore::Map::Plot::Instance* plot,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& favoredYields,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& disfavoredYields) {
    Plot = plot;
    const auto& yields = GameCore::Definitions::GetYieldDefinitions();
    for (const auto* yieldDef : yields) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDef->GetCollectionIndex());
        const int numYields = plot->GetYield(yieldType, static_cast<GameCore::PlayerTypes>(-1), false);
        if (yieldType == GameCore::YIELD_FOOD) NumFood += numYields;
        const auto yieldIndex = static_cast<std::size_t>(static_cast<int>(yieldType));
        if (!disfavoredYields[yieldIndex]) {
            const int weightedYields = numYields << (yieldType != GameCore::YIELD_GOLD);
            if (favoredYields[yieldIndex])
                NumDesiredYields += weightedYields;
            else
                NumOtherYields += weightedYields;
        }
    }
}

// Linux XP2 RVA 0x286fd20
AutoVariableString Citizens::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("m_iNumUnassignedCitizens=%i, m_iNumCitizensWorkingPlots=%i",
        m_iNumUnassignedCitizens, m_iNumCitizensWorkingPlots);
    text += ", m_aiWorkingPlot=";
    text << m_aiWorkingPlot;
    text += ", m_aiForcedWorkingPlot=";
    text << m_aiForcedWorkingPlot;
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x286fdb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Citizens & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Citizens::~Citizens() = default;
}

namespace GameCore::City {

// Linux XP2 RVA 0x286ec00
void Citizens::AssignCitizenToWorkPlot(const GameCore::Map::Plot::Instance* pPlot,
    bool bUseUnassignedPool, bool sendEvents) {
    const int index = CityHexspace::GetCityIndexFromPlot(m_pCity.get(), pPlot);
    if (index < 0 || index >= static_cast<int>(CityHexspace::GetNumPlots())) return;
    if (bUseUnassignedPool && m_aiWorkingPlot[index] >= static_cast<int>(GetPlotWorkerCapacity(pPlot))) return;
    const int previousWorkers = GetPlotIndexWorkers(index);
    ++m_aiWorkingPlot[index];
    if (index != 0) {
        ++m_iNumCitizensWorkingPlots;
        if (bUseUnassignedPool) --m_iNumUnassignedCitizens;
    }
    if (sendEvents) SendPlotIndexWorkerChange(index, previousWorkers);
}

// Linux XP2 RVA 0x286f4d0
bool Citizens::IsPlotForceWorked(const GameCore::Map::Plot::Instance * pPlot) const {
    return GetPlotForcedWorkers(pPlot) > 0;
}

} // namespace GameCore::City
