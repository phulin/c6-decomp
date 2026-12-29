#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28bd1c0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, int iX, int iY, bool bCopyingCity) {
    if (IsValidLocation(pkInstance, iX, iY) != VALID_LOCATION) return INVALID_LOCATION;
    const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
    pkInstance->m_kLocation.edit().x = iX;
    pkInstance->m_kLocation.edit().y = iY;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return VALID_LOCATION;
    GameCore::Map::Plot::Instance * pkPlot = pkMap->EditPlot(iX, iY);
    if (!pkPlot) return VALID_LOCATION;
    GameCore::Map::CityPlots & kMapCityPlots = pkMap->GetCityPlots();
    kMapCityPlots.SetPurchasedByCity(pkInstance->m_kLocation.get(), pkInstance->GetOwner(), pkInstance->GetID());
    GameCore::Map::CityPlots & kWorkingCityPlots = pkMap->GetCityPlots();
    kWorkingCityPlots.SetWorkingCity(pkInstance->m_kLocation.get(), pkInstance->GetOwner(), pkInstance->GetID());

    const GameCore::Definition::Feature * const & kFeatureDefinition =
        GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(pkPlot->GetFeatureType()));
    if (kFeatureDefinition && kFeatureDefinition->IsRemovable()) {
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
            pkPlot, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
    }

    GameCore::Reporting::Event::Send(0xfa5b1159,
        pkInstance->GetComponentID(), pkPlot->GetLocation());
    GameCore::Rules::Appeal::Get().Update(pkPlot->GetLocation());
    GameCore::Player::Instance * pkPlayer = &GameCore::Context::Globals::GetPlayer(pkInstance->GetOwner());
    const GameCore::Configuration::Game::Instance * const pconfig = GameCore::Context::Globals::GetConfiguration();
    int iPopulation = GameCore::Player::Initializer::GetStartingOtherPopulation(*pconfig);
    if (pkPlayer->GetCities().GetCount() == 1) {
        iPopulation = GameCore::Player::Initializer::GetStartingCapitalPopulation(*pconfig);
        pkInstance->EditGrowth().ChangeHousingFromStartingEraModifier(
            GameCore::Player::Initializer::GetStartingCapitalHousing(*pconfig));
        pkInstance->EditGrowth().ChangeAmenitiesFromStartingEra(
            GameCore::Player::Initializer::GetStartingCapitalAmenities(*pconfig));
    } else {
        pkInstance->EditGrowth().ChangeHousingFromStartingEraModifier(
            GameCore::Player::Initializer::GetStartingOtherHousing(*pconfig));
        pkInstance->EditGrowth().ChangeAmenitiesFromStartingEra(
            GameCore::Player::Initializer::GetStartingOtherAmenities(*pconfig));
    }

    const GameCore::ContinentTypes eCityContinent = pkPlot->GetContinentType();
    const GameCore::ContinentTypes eHomeContinent = pkPlayer->GetCities().GetHomeContinent();
    if (eCityContinent != eHomeContinent) {
        if (eCityContinent != GameCore::ContinentTypes::NO_CONTINENT &&
            eHomeContinent != GameCore::ContinentTypes::NO_CONTINENT) {
            iPopulation += pkPlayer->GetCities().GetExtraStartingPopulationOffHomeContinent();
        }
    }

    const GameCore::DistrictTypes eCityCenterDistrictType =
        GameCore::Types::GetIndex(GameCore::DistrictTypes::DISTRICT_CITY_CENTER);
    if (eCityCenterDistrictType != GameCore::DistrictTypes::NO_DISTRICT &&
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetDistrictType(
            pkPlot, eCityCenterDistrictType, pkInstance->GetOwner())) {
        GameCore::PlotCoord kDistrictLocation = pkPlot->GetLocation();
        GameCore::District::Instance * pkDistrict = GameCore::City::CManager::EditDistrictAt(kDistrictLocation);
        if (pkDistrict) {
            GameCore::City::Manager::SetComplete(pkDistrict, true, true);
            Placement::Set(pkDistrict, pkDistrict->GetLocation());
            pkMap->GetCityPlots().SetValidDomains(pkPlot);
        }
    }
    if (!pkInstance->HasDistrict()) return INVALID_LOCATION;
    pkInstance->ChangePopulation(iPopulation);
    if (!bIsUnserialzing) {
        pkInstance->EditGrowth().DoFoundCity();
        pkInstance->EditCulture().DoFoundCity();
        pkInstance->EditCitizens().DoFoundCity();
        pkInstance->EditBuildings().DoFoundCity();
        pkInstance->EditBuildQueue().DoFoundCity();
        pkInstance->EditTurnManager().DoFoundCity();
    }
    GameCore::Rules::Improvements::Get().UnitActivateImprovement(nullptr, pkPlot);
    GameCore::Context::Globals::EditPlayer(pkInstance->GetOwner()).EditDistricts().RecomputeAllCosts();
    if (GameCore::AI::IsActive() && pkInstance->HasCityBuildAI()) {
        pkInstance->EditCityBuildAI().DoFoundCity();
    }
    if (!bIsUnserialzing && !bCopyingCity) {
        GameCore::Player::Initializer::StartingBuildings(
            *pconfig, *pkPlayer, pkInstance->GetLocation(), pkInstance, eCityCenterDistrictType);
    }

    GameCore::Rules::Cities::Get().EnumerateCityMinimumDistancePlots(pkInstance,
        [](const GameCore::City::Instance * pkCity, const GameCore::Map::Plot::Instance * pkDistancePlot) {
            if (pkDistancePlot->GetCityAttributes().GetOwningCity() != pkCity->GetComponentID()) {
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x24a71ff8, 0xaa44375e),
                    pkCity->GetComponentID(), pkDistancePlot->GetLocation());
            }
        });
    pkInstance->EditCitizens().AssignCitizens();

    if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::RevealedState eVisState = GameCore::Context::Globals::GetLocalPlayerVisibility()
            .GetRevealedState(pkPlot->GetLocation());
        if (eVisState != GameCore::RevealedState::NOT_REVEALED) {
            GameCore::Reporting::Event::Send(0x1d355e83,
                pkInstance->GetComponentID(), static_cast<int>(eVisState));
        }
    }

    GameCore::Rules::Placement::ExpelOptions kExpelOptions;
    kExpelOptions.eOnFailureAction = GameCore::Rules::Placement::ExpelOptions::KILL_ON_FAILURE;
    kExpelOptions.eMapLayer = static_cast<GameCore::Map::UnitLayers>(-1);
    GameCore::Rules::Placement::Get().ExpelFromPlot(pkPlot->GetLocation(), &kExpelOptions);
    GameCore::Reporting::Event::Send(0x2b1ba0f8,
        pkInstance->GetComponentID(), pkPlot->GetLocation());
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x28bdc60
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, int iX, int iY) {
    const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
    const GameCore::City::Instance * pkCity = pkInstance->GetCity();
    if (!pkCity) return INVALID_LOCATION;
    int iPercentComplete = 100;
    if (!pkInstance->IsComplete()) {
        iPercentComplete = pkCity->GetBuildQueue().GetPercentComplete(pkInstance->GetType());
    }
    GameCore::Reporting::Event::Send(0xc3183902,
        pkInstance->GetComponentID(), pkInstance->GetLocation(), iPercentComplete, 0);
    if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::RevealedState eVisState = GameCore::Context::Globals::GetLocalPlayerVisibility()
            .GetRevealedState(iX, iY);
        if (eVisState != GameCore::RevealedState::NOT_REVEALED) {
            GameCore::Reporting::Event::Send(0x28d6ebbe,
                pkInstance->GetComponentID(), static_cast<int>(eVisState));
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x28bd810
void Placement::Remove(GameCore::City::Instance * pkInstance) {
    const GameCore::PlotCoord kLoc = pkInstance->m_kLocation.get();
    pkInstance->m_kLocation.edit().x = -9999;
    pkInstance->m_kLocation.edit().y = -9999;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    GameCore::Map::Plot::Instance * pkPlot = pkMap->EditPlot(kLoc.x, kLoc.y);
    if (!pkPlot) return;
    const GameCore::Player::CityID kCityID = pkInstance->GetComponentID();
    pkInstance->EditBuildQueue().RemoveAll();
    pkInstance->EditBuildings().RemoveAllBuildings();
    pkInstance->EditDistricts().DestroyAll();
    GameCore::Map::CityPlots & kMapCityPlots = GameCore::Context::Globals::EditMap()->GetCityPlots();
    {
        eastl::vector<int, eastl::allocator> kPlots;
        kMapCityPlots.GetPurchasedPlots(pkInstance->GetComponentID(), kPlots);
        for (int kCityPlot : kPlots) {
            GameCore::Map::Plot::Instance * pkPurchasedPlot = pkMap->EditPlot(kCityPlot);
            if (pkPurchasedPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
                pkMap->GetImprovementBuilder().SetImprovementType(pkPurchasedPlot,
                    static_cast<GameCore::ImprovementTypes>(-1), static_cast<GameCore::PlayerTypes>(-1),
                    static_cast<GameCore::DirectionTypes>(-1), false);
            }
        }
    }
    GameCore::Reporting::Event::Send(0x1d355e83, kCityID, 0);
    GameCore::Reporting::Event::Send(0x53f22816, kCityID);
    kMapCityPlots.Clear(kCityID);
    if (pkPlot->IsCoastalLand(-1) && pkPlot->HasCityAttributes()) {
        pkMap->GetCityPlots().SetValidDomains(pkPlot);
    }
}

// Linux XP2 RVA 0x28bda20
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, int iX, int iY) {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return INVALID_LOCATION;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iX, iY);
    if (!pkPlot) return INVALID_LOCATION;
    if (pkPlot->IsImpassable()) return INVALID_LOCATION;
    if (pkPlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1)) {
        const GameCore::Definition::Feature * const & kFeatureDefinition =
            GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(pkPlot->GetFeatureType()));
        if (!kFeatureDefinition->IsSettlement()) return INVALID_LOCATION;
    }
    if (pkPlot->IsDistrict()) return INVALID_LOCATION;
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        if (pkPlot->IsOwned() && pkPlot->GetOwner() != kPlayer.GetID()) return INVALID_LOCATION;
    } else if (pkPlot->IsOwned()) {
        return INVALID_LOCATION;
    }
    if (pkPlot->IsWater()) return INVALID_LOCATION;
    if (GameCore::Rules::Cities::Get().FindCityWithinMinimumDistanceToCity(pkPlot).IsValid())
        return INVALID_LOCATION;
    const int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
    if (iRange >= -iRange) {
        for (int iDX = -iRange; iDX <= iRange; ++iDX) {
            for (int iDY = -iRange; iDY <= iRange; ++iDY) {
                const GameCore::Map::Plot::Instance * pLoopPlot =
                    pkMap->GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), iDX, iDY, iRange);
                if (!pLoopPlot || !pLoopPlot->IsCity()) continue;
                if (pLoopPlot->GetLandmass() == pkPlot->GetLandmass()) return INVALID_LOCATION;
                const GameCore::PlotCoord kLoopLocation = pLoopPlot->GetLocation();
                const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
                if (pkMap->GetPlotDistance(kLoopLocation, kPlotLocation) < iRange) return INVALID_LOCATION;
            }
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x28bd7a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidLocation(GameCore::City::Instance * pkInstance, int iX, int iY) {
    const GameCore::PlotCoord kPrevLocation = pkInstance->GetLocation();
    if (kPrevLocation.IsValid()) return INVALID_LOCATION;
    return IsValidFoundLocation(pkInstance->GetOwner(), iX, iY) ? VALID_LOCATION : INVALID_LOCATION;
}

} // namespace GameCore::City
