#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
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
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include <cmath>
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/auto/GameCore/AI/GameEffectAnalysis.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd1c0
GameEffectAnalysis::AnalysisData* CityDistrictProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const FixedPoint multiplier{float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f};
    if (multiplier != FixedPoint{0}) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            316, 0x33, 0) DistrictProductionData;
        data->m_multiplier = multiplier;
    }
    return data;
}

// Linux XP2 RVA 0x20bd310
bool CityDistrictProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;

    for (const auto& district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes districtType =
            DistrictTypes(district->GetCollectionIndex());
        if (!analysis.Player->GetDistricts().CanEverZone(districtType)) continue;
        if (analysis.City->GetDistricts().HasDistrict(districtType, true, false)) continue;

        const auto* location =
            analysis.City->GetCityBuildAI().GetBestLocationFor(districtType, false);
        if (!location) continue;

        analysis.ExpectedBonusValue +=
            analysis.City->GetCityBuildAI().PresentValueOf(districtType, location).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20bd430
GameEffectAnalysis::AnalysisData* AttachModifierEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto id = processor.GetStringValue("ModifierId", nullptr);
    if (!id.empty()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            928, 0x33, 0) ModifierData;
        const auto definition = Context::Globals::GetGame()->GetGameEffects()
            ->GetModifierSystem().GetModifierDefinition(id);
        if (definition) {
            Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
                definition, data->m_subModifier);
        }
    }
    return data;
}

// Linux XP2 RVA 0x20bd5d0
bool AttachModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData) return false;
    const auto* data = static_cast<const ModifierData*>(baseData);
    GameModifierAnalysis newModifierAnalysis(analysis);
    if (Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
            .AnalyzeModifier(newModifierAnalysis, data->m_subModifier, changes)) {
        analysis.ExpectedBonusValue = newModifierAnalysis.ExpectedBonusValue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bd670
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5546, 0x33, 0) BuildingData;
        data->m_religiousBuilding = BuildingTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bd740
bool AddReligiousBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData || !analysis.Player) return false;

    const auto* data = static_cast<const BuildingData*>(baseData);
    if (data->m_religiousBuilding != BuildingTypes(UINT32_MAX)) {
        FixedPoint buildingValue(0);
        const GameCore::PlotCoord invalidPlot;
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            const FixedPoint value = ValueManager::Value(
                data->m_religiousBuilding, FixedPoint(analysis.DiscountRate), analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, city, invalidPlot, changes);
            buildingValue = buildingValue < value ? value : buildingValue;
        }
        analysis.ExpectedBonusValue += buildingValue.AsInt();
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20bd8c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingMultEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) BuildingData;
        data->m_yield = YieldTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bd990
bool AddReligiousBuildingMultEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData && analysis.Player;
}

// Linux XP2 RVA 0x20bd9b0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    UnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            457, 0x33, 0) UnitData;
        data->m_religiousUnit = UnitTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bda80
bool AddReligiousUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;

    const auto* data = static_cast<const UnitData*>(baseData);
    if (data->m_religiousUnit != static_cast<UnitTypes>(-1)) {
        FixedPoint unitValue(0);
        GameCore::PlotCoord invalidPlot;
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            const FixedPoint cityValue = ValueManager::Value(
                data->m_religiousUnit, FixedPoint(analysis.DiscountRate), analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, city) / FixedPoint(10);
            unitValue = std::max(unitValue, cityValue);
        }

        analysis.ExpectedBonusValue += unitValue.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bdc00
GameEffectAnalysis::AnalysisData* AdjustBuildingProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex(
        "DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX && district == UINT32_MAX) return nullptr;
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        499, 0x33, 0) BuildingProductionData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_building = BuildingTypes(int(building));
    data->m_district = DistrictTypes(int(district));
    if (building != UINT32_MAX) {
        const auto* row = Definitions::GetBuildingDefinitions().At(building);
        int requiredDistrict = -1;
        if (row->GetPrereqDistrictReference())
            requiredDistrict = row->GetPrereqDistrictReference()->GetCollectionIndex();
        data->m_requiredDistrict = DistrictTypes(requiredDistrict);
        int requiredTech = -1;
        if (row->GetPrereqTechReference())
            requiredTech = row->GetPrereqTechReference()->GetCollectionIndex();
        data->m_requiredTech = TechTypes(requiredTech);
        int requiredCivic = -1;
        if (row->GetPrereqCivicReference())
            requiredCivic = row->GetPrereqCivicReference()->GetCollectionIndex();
        data->m_requiredCivic = CivicTypes(requiredCivic);
        data->m_requiresPlacement = row->IsRequiresPlacement();
        data->m_alreadyBuilt = row->GetMaxWorldInstances() > 0 &&
            City::Manager::GetNumBuildings(data->m_building) >= row->GetMaxWorldInstances();
    } else if (district != UINT32_MAX) {
        const auto* row = Definitions::GetDistrictDefinitions().At(district);
        data->m_requiredDistrict = DistrictTypes(-1);
        int requiredTech = -1;
        if (row->GetPrereqTechReference())
            requiredTech = row->GetPrereqTechReference()->GetCollectionIndex();
        data->m_requiredTech = TechTypes(requiredTech);
        int requiredCivic = -1;
        if (row->GetPrereqCivicReference())
            requiredCivic = row->GetPrereqCivicReference()->GetCollectionIndex();
        data->m_requiredCivic = CivicTypes(requiredCivic);
        data->m_alreadyBuilt = false;
        data->m_requiresPlacement = true;
    }
    return data;
}

// Linux XP2 RVA 0x20bdf20
bool AdjustBuildingProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const BuildingProductionData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (!analysis.City) return true;

    if (data->m_building != BuildingTypes(-1) &&
        !analysis.City->GetBuildings().HasBuilding(data->m_building)) {
        if (data->m_alreadyBuilt) return true;
        if (data->m_requiredDistrict != DistrictTypes(-1) &&
            !analysis.City->GetDistricts().HasDistrict(data->m_requiredDistrict, false, false)) return true;
        if (data->m_requiresPlacement &&
            !analysis.City->GetCityBuildAI().GetBestLocationFor(data->m_building, nullptr, nullptr)) return true;

        int turnsToPrereq = analysis.Player->GetResearchAI().EstimatedTurnsToResearch(data->m_requiredTech);
        const int turnsToCivic = analysis.Player->GetCultureAI().EstimatedTimeToResearch(data->m_requiredCivic);
        if (turnsToPrereq < turnsToCivic) turnsToPrereq = turnsToCivic;
        if (analysis.StartTurn + turnsToPrereq >= analysis.TimeHorizon) return true;

        const int turnsToBuildWithout = analysis.City->GetBuildQueue().GetTurnsLeft(
            data->m_building, FixedPoint{0}, FeatureTypes(-1), ResourceTypes(-1));
        const int turnsToBuildWith = analysis.City->GetBuildQueue().GetTurnsLeft(
            data->m_building, data->m_multiplier, FeatureTypes(-1), ResourceTypes(-1));
        const int endTurn = std::min(
            analysis.StartTurn + turnsToPrereq + turnsToBuildWith, analysis.TimeHorizon);
        const FixedPoint baseOdds = analysis.City->GetCityBuildAI().OddsOfBuilding(
            data->m_building, analysis.TimeHorizon);
        const FixedPoint cost = Definitions::GetBuildingDefinitions()
            .At(static_cast<unsigned int>(data->m_building))->GetCost();
        const FixedPoint perTurnBonus = cost * FixedPoint{turnsToBuildWithout - turnsToBuildWith} /
            FixedPoint{std::max(1, int(unsigned(turnsToBuildWithout) * unsigned(turnsToBuildWith)))};
        const FixedPoint normalBonus = ValueManager::DiscountIncomeStream(
            perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn + turnsToPrereq);
        analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
            normalBonus, YIELD_PRODUCTION, nullptr).AsInt();
        return true;
    }

    if (data->m_district == DistrictTypes(-1) ||
        analysis.City->GetDistricts().HasDistrict(data->m_district, false, true)) return true;

    int turnsToPrereq = analysis.Player->GetResearchAI().EstimatedTurnsToResearch(data->m_requiredTech);
    const int turnsToCivic = analysis.Player->GetCultureAI().EstimatedTimeToResearch(data->m_requiredCivic);
    if (turnsToPrereq < turnsToCivic) turnsToPrereq = turnsToCivic;
    if (analysis.StartTurn + turnsToPrereq >= analysis.TimeHorizon) return true;

    int turnsToBuildWithout = analysis.City->GetBuildQueue().GetTurnsLeft(
        data->m_district, FeatureTypes(-1), ResourceTypes(-1), FixedPoint{0}, nullptr);
    if (turnsToBuildWithout <= 0) turnsToBuildWithout = 1;
    int turnsToBuildWith = analysis.City->GetBuildQueue().GetTurnsLeft(
        data->m_district, FeatureTypes(-1), ResourceTypes(-1), data->m_multiplier, nullptr);
    if (turnsToBuildWith <= 0) turnsToBuildWith = 1;
    const int endTurn = std::min(
        analysis.StartTurn + turnsToPrereq + turnsToBuildWith, analysis.TimeHorizon);
    const FixedPoint cost = analysis.Player->GetDistricts().GetCost(data->m_district);
    const FixedPoint perTurnBonus = cost * FixedPoint{turnsToBuildWithout - turnsToBuildWith} /
        FixedPoint{int(std::max(1u, unsigned(turnsToBuildWithout) * unsigned(turnsToBuildWith)))};
    const FixedPoint normalBonus = ValueManager::DiscountIncomeStream(
        perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
        ValueManager::DiscountIncomeStream(
            perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn + turnsToPrereq);
    analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
        normalBonus, YIELD_PRODUCTION, nullptr).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20be480
GameEffectAnalysis::AnalysisData* AdjustBuildingPurchaseCostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BuildingPurchaseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4299, 0x33, 0) BuildingPurchaseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20be570
bool AdjustBuildingPurchaseCostEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData && analysis.Player) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto* data = static_cast<const BuildingPurchaseData*>(baseData);
    FixedPoint expectedValue{0};
    const auto halfTreasury = analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.25f};
    const auto halfIncome = analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.25f};
    expectedValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(halfTreasury * FixedPoint{data->m_amount},
                                      GameCore::YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    expectedValue += ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(halfIncome * FixedPoint{data->m_amount},
                                      GameCore::YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

// Linux XP2 RVA 0x20be770
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX && yield != UINT32_MAX) {
        const int amount = processor.GetNumericValue("Amount", 0).AsInt();
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            688, 0x33, 0) BuildingYieldData;
        data->m_amount = amount;
        data->m_building = static_cast<BuildingTypes>(building);
        data->m_yield = static_cast<YieldTypes>(yield);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20be900
bool AdjustBuildingYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        FixedPoint bonus = ValueManager::NormalizeYields(data->m_amount, data->m_yield, analysis.Player);
        if (!analysis.City->GetBuildings().HasBuilding(data->m_building)) bonus *= FixedPoint{0.5f};
        FixedPoint normalBonus =
            ValueManager::DiscountIncomeStream(bonus, analysis.DiscountRate, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(bonus, analysis.DiscountRate, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(normalBonus.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20bea50
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldModifier::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX && yield != UINT32_MAX) {
        const int amount = processor.GetNumericValue("Amount", 0).AsInt();
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            887, 0x33, 0) BuildingYieldData;
        data->m_amount = amount / 100;
        data->m_building = BuildingTypes(int(building));
        data->m_yield = YieldTypes(int(yield));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bec20
bool AdjustBuildingYieldModifier::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const BuildingYieldData*>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        if (analysis.City->GetBuildings().HasBuilding(data->m_building)) {
            const auto bonus = ValueManager::NormalizeYields(
                analysis.City->CalculateYieldFromOwnedBuilding(data->m_building, data->m_yield) * data->m_amount,
                data->m_yield, analysis.Player);
            const auto normalBonus = ValueManager::DiscountTimedIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
            analysis.ExpectedBonusValue += normalBonus.AsInt();
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20bed20
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldForDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (district != UINT32_MAX && yield != UINT32_MAX) {
        const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
        if (!amount) return nullptr;
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            780, 0x33, 0) DistrictYieldData;
        data->m_amount = amount;
        data->m_district = DistrictTypes(int(district));
        data->m_yield = YieldTypes(int(yield));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20beef0
bool AdjustBuildingYieldForDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* data = static_cast<const DistrictYieldData*>(baseData);

    if (analysis.City) {
        const auto* district = analysis.DistrictInstance;
        if (!district) {
            district = analysis.City->GetDistricts().GetDistrict(data->m_district, true);
        }

        if (district) {
            const auto* districtDef =
                Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(district->GetType()));
            if (districtDef->GetReplacesCollection().GetCount()) {
                districtDef = districtDef->GetReplacesCollection().At(0)->GetBaseDistrictReference();
            }
            for (const auto* const districtBuilding : districtDef->GetBuildingCollectionReference()) {
                if (analysis.Player && !analysis.Player->GetCities().CanEverConstruct(
                        static_cast<BuildingTypes>(districtBuilding->GetCollectionIndex()))) {
                    continue;
                }

                int currentYield = 0;
                for (const auto& bldgYield : districtBuilding->GetYieldChanges()) {
                    if (bldgYield->GetYieldReference()->GetCollectionIndex() ==
                        static_cast<uint32_t>(data->m_yield)) {
                        currentYield += bldgYield->GetYieldChange();
                    }
                }

                FixedPoint bonus = ValueManager::DiscountTimedIncomeStream(
                    ValueManager::NormalizeYields(data->m_amount * currentYield, data->m_yield, analysis.Player),
                    analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon);
                if (!analysis.City->GetBuildings().HasBuilding(
                        static_cast<BuildingTypes>(districtBuilding->GetCollectionIndex()))) {
                    bonus *= 0.5f;
                }
                analysis.ExpectedBonusValue += bonus.AsInt();
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x20bf170
GameEffectAnalysis::AnalysisData* AdjustCityAirDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AirDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        851, 0x33, 0) AirDefenseData;
    data->m_amount = amount / 100;
    return data;
}

// Linux XP2 RVA 0x20bf2b0
bool AdjustCityAirDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const auto cityValue = ValueManager::CityValue(*known, analysis.Player);
    analysis.ExpectedBonusValue += unsigned((cityValue * FixedPoint{0.01f}).AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf380
GameEffectAnalysis::AnalysisData* AdjustCityUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityUnitsData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float multiplier = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    const auto start = processor.GetDefinitionIndex("StartEra", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEra", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!multiplier) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        891, 0x33, 0) CityUnitsData;
    data->m_amount = multiplier;
    data->m_startEra = EraTypes(int(start));
    data->m_endEra = EraTypes(int(end));
    return data;
}

// Linux XP2 RVA 0x20bf540
bool AdjustCityUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.City) return false;

    const auto* data = static_cast<const CityUnitsData*>(baseData);
    const GameCore::Player::Instance* player = analysis.Player;
    if (!player) {
        player = &GameCore::Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
    }

    if (player->GetEra() < data->m_startEra && data->m_startEra != EraTypes::NO_ERA) return true;
    if (player->GetEra() > data->m_endEra && data->m_endEra != EraTypes::NO_ERA) return true;

    const auto normalized = ValueManager::NormalizeYields(
        analysis.City->GetYield(YIELD_PRODUCTION) * data->m_amount,
        YIELD_PRODUCTION, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(
        normalized,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt() >> 1;
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf690
GameEffectAnalysis::AnalysisData* AdjustCityUnitDomainProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    if (amount) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            932, 0x33, 0) CityUnitsDomainData;
        data->m_amount = amount;
        data->m_domain = static_cast<DomainTypes>(Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str())));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bf7e0
bool AdjustCityUnitDomainProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityUnitsDomainData*>(baseData);
    if (!data || !analysis.City) return false;

    if (!analysis.Player) {
        Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    }
    if (data->m_domain != DomainTypes::NO_DOMAIN) {
        const FixedPoint expectedBonus = ValueManager::NormalizeYields(
            analysis.City->GetYield(YIELD_PRODUCTION) * FixedPoint{data->m_amount},
            YIELD_PRODUCTION, analysis.Player);
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            expectedBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt() >> 1;
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20bf900
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAmenetiesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAmenetiesData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            970, 0x33, 0) CityAmenetiesData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bf9f0
bool AdjustCityAmenetiesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.DistrictInstance) return false;
    const auto* player = analysis.Player;
    if (!player) player = &Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    const auto* city = analysis.DistrictInstance->GetCity();
    const auto value = ValueManager::AmenityValue(*player, *city, 1, FixedPoint{analysis.DiscountRate},
                                                  analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20bfab0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAmenetiesGovEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAmenetiesData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1004, 0x33, 0) CityAmenetiesData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bfba0
bool AdjustCityAmenetiesGovEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.DistrictInstance) return false;
    const auto* player = analysis.Player;
    if (!player) player = &Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    const auto* city = analysis.DistrictInstance->GetCity();
    const auto value = ValueManager::AmenityValue(*player, *city, 1, FixedPoint{analysis.DiscountRate},
                                                  analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfc60
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAttacksEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAttacksData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8371, 0x33, 0) CityAttacksData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bfd50
bool AdjustCityAttacksEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;

    const auto* cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(
        analysis.City->GetComponentID());
    if (!cityKnowledge) return true;

    auto value = ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f};
    if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
        value *= FixedPoint{20};
    } else {
        int nearestEnemyCityDistance = -1;
        const auto& playerDiplomacy = analysis.Player->GetDiplomacy();
        const auto* map = GameCore::Context::Globals::GetMap();
        for (const auto& enemyCityKnowledge :
             analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (!playerDiplomacy.IsAtWarWith(enemyCityKnowledge.GetOwner())) continue;
            const int distance = map->GetPlotDistance(
                analysis.City->GetLocation(), enemyCityKnowledge.GetLocation());
            if (nearestEnemyCityDistance < 0 || distance < nearestEnemyCityDistance)
                nearestEnemyCityDistance = distance;
        }
        if (nearestEnemyCityDistance > 0 && nearestEnemyCityDistance < 20)
            value *= FixedPoint{20 - nearestEnemyCityDistance};
    }
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20bff30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityCombatBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityCombatData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6655, 0x33, 0) CityCombatData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0020
bool AdjustCityCombatBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    auto value = ValueManager::CityValue(*known, analysis.Player) * FixedPoint{0.01f};
    value *= FixedPoint{static_cast<const CityCombatData*>(baseData)->m_amount / 10};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0130
GameEffectAnalysis::AnalysisData* AdjustCityCorpsArmyProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CorpsDiscountData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1139, 0x33, 0) CorpsDiscountData;
        data->m_amount = float(amount) * 0.01f;
        const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
        data->m_domain = DomainTypes(Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str())));
    }
    return data;
}

// Linux XP2 RVA 0x20c02d0
bool AdjustCityCorpsArmyProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* const data = static_cast<const CorpsDiscountData*>(baseData);
    if (!data || !analysis.Player || !analysis.City) return false;

    const CityBuild& cityAi = analysis.City->GetCityBuildAI();
    const FixedPoint value = data->m_amount * cityAi.PresentValueOf(
        cityAi.GetBestUnitToBuild(data->m_domain));

    bool canFormCorps = false;
    if (Rules::Units::Get().CanFormMilitaryFormation(
            analysis.Player->GetID(), data->m_domain,
            static_cast<MilitaryFormationTypes>(1), nullptr)) {
        analysis.ExpectedBonusValue += value.AsInt();
        canFormCorps = true;
    }

    if (Rules::Units::Get().CanFormMilitaryFormation(
            analysis.Player->GetID(), data->m_domain,
            static_cast<MilitaryFormationTypes>(2), nullptr)) {
        analysis.ExpectedBonusValue += value.AsInt();
    } else if (!canFormCorps) {
        analysis.ExpectedBonusValue += (value * FixedPoint{0.5f}).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0410
GameEffectAnalysis::AnalysisData* AdjustCityBorderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CultureYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1192, 0x33, 0) CultureYieldData;
    data->m_percentIncrease = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20c0550
bool AdjustCityBorderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (analysis.City) {
        const auto& city = *analysis.City;
        const auto* data = static_cast<const CultureYieldData*>(baseData);
        auto stream = ValueManager::NormalizeYields(
            data->m_percentIncrease * city.GetYield(YIELD_CULTURE), YIELD_CULTURE, analysis.Player);
        stream *= FixedPoint{0.5f};
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20c06b0
GameEffectAnalysis::AnalysisData* AdjustCityEntertainmentEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    EntertainmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5018, 0x33, 0) EntertainmentData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c07a0
bool AdjustCityEntertainmentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;

    const int amount = static_cast<const EntertainmentData*>(baseData)->m_amount;
    const auto value = ValueManager::AmenityValue(
        *analysis.Player, *analysis.City, amount, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c0830
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityExtraAccumulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAccumulationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1254, 0x33, 0) CityAccumulationData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0920
bool AdjustCityExtraAccumulationEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * const data = static_cast<const CityAccumulationData *>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;

    const City::Resources & cityResources = analysis.City->GetResources();
    for (auto * const & resource : Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceClassTypeHash() != 0xc163880au) continue;

        if (cityResources.CountLocalResourceTypes(
                static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) <= 0) continue;

        const int iBonus = cityResources.CountLocalResourceTypes(
            static_cast<ResourceTypes>(resource->GetCollectionIndex()), false) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, static_cast<ResourceTypes>(resource->GetCollectionIndex()), iBonus,
            FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20c0a90
GameEffectAnalysis::AnalysisData* AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    LuxuryDiversityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2597, 0x33, 0) LuxuryDiversityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0b80
bool AdjustCityExtraAmenityForLuxuryDiversityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;

    const auto* data = static_cast<const LuxuryDiversityData*>(baseData);
    const auto amount = data->m_amount * analysis.City->GetResources().CountLocalResources(
        static_cast<GameCore::ResourceClassTypes>(GameCore::Utilities::MakeHash("RESOURCECLASS_LUXURY")));
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City, amount,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c0c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityFreePowerEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FreePowerData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1330, 0x33, 0) FreePowerData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c0d40
bool AdjustCityFreePowerEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    if (analysis.City) {
        const auto value = ValueManager::PowerValue(*analysis.Player, *analysis.City,
            static_cast<const FreePowerData*>(baseData)->m_amount, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
        return true;
    }
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0de0
GameEffectAnalysis::AnalysisData* AdjustCityGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1361, 0x33, 0) GreatPersonData;
        // XP2 applies the percentage conversion twice before Q8 assignment.
        data->m_percentIncrease = amount * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c0f30
bool AdjustCityGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;
    for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
        if (!row->GetPseudoYieldReference()) continue;
        const auto collectionIndex = row->GetPseudoYieldReference()->GetCollectionIndex();
        if (collectionIndex == UINT32_MAX) continue;
        const auto yield = PseudoYieldTypes(int(collectionIndex));
        const auto currentYield = analysis.City->GetCityBuildAI().GetCityPseudoYield(yield);
        const auto delta = currentYield * static_cast<const GreatPersonData*>(baseData)->m_percentIncrease;
        // Each valid class replaces the score, including any earlier bonus.
        analysis.ExpectedBonusValue = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                delta, yield, analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c10a0
GameEffectAnalysis::AnalysisData* AdjustCityGrowthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityGrowthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1399, 0x33, 0) CityGrowthData;
        data->m_multiplier = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c11e0
bool AdjustCityGrowthEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityGrowthData*>(baseData);
    if (!data) return false;

    const int STANDARD_SURPLUS_FOOD = 2;
    if (analysis.City) {
        analysis.Yield = static_cast<YieldTypes>(-1);
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                analysis.City->GetGrowth().GetFoodSurplus() * data->m_multiplier,
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    } else {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                data->m_multiplier * FixedPoint{STANDARD_SURPLUS_FOOD},
                GameCore::YIELD_FOOD, nullptr),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    IgnoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4041, 0x33, 0) IgnoreData;
    data->m_shouldIgnore = amount;
    return data;
}

// Linux XP2 RVA 0x20c13d0
bool AdjustCityIgnoreStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    for (const auto& resource : Definitions::GetResourceDefinitions()) {
        if (!Definition::Utility::IsResourceStrategic(
                static_cast<ResourceTypes>(resource->GetCollectionIndex())))
            continue;

        if (ValueManager::GainResourceValue(
                *analysis.Player,
                static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                1, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon) >
            FixedPoint{0}) {
            const auto currentProduction =
                analysis.City->GetCityBuildAI().GetCityYield(GameCore::YIELD_PRODUCTION);
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    currentProduction, GameCore::YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1590
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityInnerDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    InnerDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4299, 0x33, 0) InnerDefenseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1680
bool AdjustCityInnerDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges &) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().GetAttackStrength(false) > FixedPointT<8>(0) &&
        analysis.City->GetDistrict().GetDefenseStrength(false).AsInt() > 0) {
        analysis.ExpectedBonusValue += static_cast<const InnerDefenseData *>(baseData)->m_amount;
    }
    return true;
}

// Linux XP2 RVA 0x20c1720
GameEffectAnalysis::AnalysisData* AdjustCityOuterDefenseEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    OuterDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5214, 0x33, 0) OuterDefenseData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1810
bool AdjustCityOuterDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().HasWalls()) {
        analysis.ExpectedBonusValue += static_cast<const OuterDefenseData*>(baseData)->m_multiplier;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1860
GameEffectAnalysis::AnalysisData* AdjustCityPopulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityPopData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3984, 0x33, 0) CityPopData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1950
bool AdjustCityPopulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityPopData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    int foodNeeded = 0;
    for (int extraPop = 0; extraPop < data->m_amount; ++extraPop) {
        foodNeeded += Rules::Economic::Get().GetGrowthThreshold(analysis.City->GetPopulation() + extraPop);
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{foodNeeded}, GameCore::YIELD_FOOD, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1a40
GameEffectAnalysis::AnalysisData* AdjustCityProductionBuilding::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1587, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1b30
bool AdjustCityProductionBuilding::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.5f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1c00
GameEffectAnalysis::AnalysisData* AdjustCityProductionDistrict::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1617, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1cf0
bool AdjustCityProductionDistrict::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.25f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1dc0
GameEffectAnalysis::AnalysisData* AdjustCityProductionUnit::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ProductionChange* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6514, 0x33, 0) ProductionChange;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1eb0
bool AdjustCityProductionUnit::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionChange*>(baseData);
    if (!data) return false;
    if (analysis.City || analysis.DistrictInstance) {
        FixedPoint bonusProduction = data->m_amount * 0.5f;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonusProduction, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20c1f80
GameEffectAnalysis::AnalysisData* AdjustCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1690, 0x33, 0) CityPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c20e0
bool AdjustCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20c20f0
GameEffectAnalysis::AnalysisData* AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CityRangeStrikeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1716, 0x33, 0) CityRangeStrikeData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c21e0
bool AdjustCityRangeStrikeEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityRangeStrikeData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    if (analysis.City->GetDistrict().GetAttackStrength(false).AsInt() > 0) {
        analysis.ExpectedBonusValue +=
            analysis.City->GetDistrict().GetAttackStrength(false).AsInt() * data->m_multiplier / 100;
    }
    return true;
}

// Linux XP2 RVA 0x20c2280
GameEffectAnalysis::AnalysisData* AdjustCityReligiousPressureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityReligionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4346, 0x33, 0) CityReligionData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c23c0
bool AdjustCityReligiousPressureEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* const data = static_cast<const CityReligionData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    if (analysis.Player->GetReligiousAI().GetFavoredReligion() == GameCore::ReligionTypes(-1))
        return true;
    if (analysis.City->GetReligion().GetMajorityReligion() !=
        analysis.Player->GetReligiousAI().GetFavoredReligion()) return true;

    analysis.ExpectedBonusValue +=
        (data->m_amount * analysis.City->GetReligion().GetPressureFromCity()).AsInt();
    return true;
}

// Linux XP2 RVA 0x20c2490
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySiegeProtectionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySiegeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1784, 0x33, 0) CitySiegeData;
    data->m_protect = amount;
    return data;
}

// Linux XP2 RVA 0x20c2560
bool AdjustCitySiegeProtectionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City) {
        const auto* const cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase()
            .GetKnownCity(analysis.City->GetComponentID());
        if (cityKnowledge) {
            if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.2f}).AsInt());
            } else {
                analysis.ExpectedBonusValue += unsigned(
                    (ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f}).AsInt());
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x20c2670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCitySpyDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CitySpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Protected", false);
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1824, 0x33, 0) CitySpyData;
        data->m_amount = float(amount) * 0.01f;
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c2780
bool AdjustCitySpyDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const auto* known = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(analysis.City->GetComponentID());
    if (!known) return true;
    const int count = analysis.City->GetDistricts().GetNumDistricts(true, true, false, true, false);
    // The native 0.001f coefficient quantizes to zero in Q8.
    const auto value = ValueManager::CityValue(*known, analysis.Player) *
                       FixedPoint{count} * FixedPoint{0.001f};
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c28a0
GameEffectAnalysis::AnalysisData* AdjustCityTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("ScalingFactor", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1866, 0x33, 0) CityTourismData;
        data->m_multiplier = float(amount) * 0.01f;
        data->m_improvement = static_cast<ImprovementTypes>(
            processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
        data->m_greatWorkType = static_cast<GreatWorkObjectTypes>(
            processor.GetDefinitionIndex("GreatWorkObjectType", Definitions::GetGreatWorkObjectTypeDefinitions(), UINT32_MAX));
        data->m_effectsWonders = processor.GetBooleanValue("BoostsWonders", false);
    }
    return data;
}

// Linux XP2 RVA 0x20c2a80
bool AdjustCityTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    FixedPoint extraTourism{0};
    if (data->m_greatWorkType != static_cast<GreatWorkObjectTypes>(-1)) {
        const auto& gwDefs = Definitions::GetGreatWorkObjectTypeDefinitions();
        (void)gwDefs;
        const int numGreatWorks = analysis.City->GetBuildings().GetNumGreatWorks(data->m_greatWorkType);
        if (numGreatWorks > 0) {
            const int baseTourism = analysis.City->GetBuildings().GetTourismFromGreatWorks(false) / numGreatWorks;
            extraTourism += data->m_multiplier * FixedPoint{baseTourism};
        }
    }

    const FixedPoint tourismBonus = ValueManager::NormalizePseudoYields(
        extraTourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountTimedIncomeStream(
        tourismBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2bc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTourismImprovementsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTourismImprovementData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1918, 0x33, 0) CityTourismImprovementData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c2cb0
bool AdjustCityTourismImprovementsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.City && analysis.Player) {
        const auto* data = static_cast<const CityTourismImprovementData*>(baseData);
        FixedPoint tourism{0};
        tourism += FixedPoint{analysis.City->GetCulture().GetTourismFromImprovements() + data->m_amount};
        const auto income = ValueManager::NormalizePseudoYields(
            tourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
        const auto value = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2dc0
GameEffectAnalysis::AnalysisData* AdjustCityTourismInEraEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int modifier = processor.GetNumericValue("Modifier", 0).AsInt();
    if (modifier) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4444, 0x33, 0) CityTourismData;
        data->m_multiplier = modifier;
        data->m_era = static_cast<EraTypes>(
            processor.GetDefinitionIndex("MinimumEra", Definitions::GetEraDefinitions(), UINT32_MAX));
    }
    return data;
}

// Linux XP2 RVA 0x20c2ef0
bool AdjustCityTourismInEraEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.City || (!analysis.Player && data->m_era != static_cast<EraTypes>(-1))) return true;

    const int currentTourism = analysis.City->GetCulture().GetReligiousTourism() +
        analysis.City->GetCulture().GetNonreligiousTourism();
    FixedPoint bonus{float(data->m_multiplier) * 0.01f * float(currentTourism)};

    float eraMultiplier = 1.0f;
    if (data->m_era != static_cast<EraTypes>(-1)) {
        const int eraDifference = int(data->m_era) - int(analysis.Player->GetEra());
        eraMultiplier = std::max(1.0f - 0.1f * float(eraDifference), 1.0f);
    }
    bonus *= FixedPoint{eraMultiplier};
    bonus = ValueManager::NormalizePseudoYields(
        bonus, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3090
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTourismPerFeatureEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTourismFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1995, 0x33, 0) CityTourismFeatureData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c3180
bool AdjustCityTourismPerFeatureEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const CityTourismFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    int iNumFeatures = 0;
    const int iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const Map::Plot::Instance* pPlot =
            City::CityHexspace::GetPlotFromCityIndex(analysis.City, iI);
        if (pPlot && pPlot->GetFeatureType() != FeatureTypes::NO_FEATURE) ++iNumFeatures;
    }

    FixedPoint extraTourism{0};
    extraTourism += FixedPoint{iNumFeatures + data->m_Amount};
    const FixedPoint tourismBonus = ValueManager::NormalizePseudoYields(
        extraTourism, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1));
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        tourismBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c32d0
GameEffectAnalysis::AnalysisData* AdjustCityYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2041, 0x33, 0) YieldChangeData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c3400
bool AdjustCityYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data || !analysis.City || (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield))
        return false;
    const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_multiplier}, data->m_yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20c34d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2079, 0x33, 0) YieldModifierData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c3600
bool AdjustCityYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.City && (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_yield)) {
        FixedPoint value = ValueManager::NormalizeYields(
            int(unsigned(std::min(analysis.City->GetYield(data->m_yield).AsInt(), 100)) *
                unsigned(data->m_multiplier)) * 0.01f,
            data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            value, analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20c3700
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBanCityProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2112, 0x33, 0) ProductionData;
    data->bannedBuilding = BuildingTypes(processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX));
    data->bannedDistrict = DistrictTypes(processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    data->bannedProject = ProjectTypes(processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX));
    data->banAllDistrictBuildings = processor.GetBooleanValue("BanDistrictBuildings", false);
    return data;
}

// Linux XP2 RVA 0x20c3860
bool AdjustBanCityProductionEffect::Analyze(GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData * baseData, AiMapChanges &) const {
    if (!baseData) return false;

    const auto * data = static_cast<const ProductionData *>(baseData);
    int netCities = 0;
    if (analysis.Player && analysis.Player->GetID() == analysis.Opponent) {
        for (const auto & city : analysis.Player->GetCities()) {
            if (data->bannedBuilding != BuildingTypes(UINT32_MAX)) {
                if (city.GetBuildings().HasBuilding(data->bannedBuilding)) ++netCities;
                else --netCities;
            }

            if (data->bannedProject != ProjectTypes(UINT32_MAX)) {
                auto&& v_ = Definitions::GetProjectDefinitions();
                const auto & projectDef = v_.At(static_cast<uint32_t>(data->bannedProject));
                if (projectDef->GetPrereqDistrictReference()) {
                    const DistrictTypes neededDistrict = DistrictTypes(
                        projectDef->GetPrereqDistrictReference()->GetCollectionIndex());
                    if (neededDistrict != DistrictTypes(UINT32_MAX)) {
                        if (city.GetDistricts().HasDistrict(neededDistrict, true, true)) --netCities;
                        else ++netCities;
                    }
                }
            }

            if (data->bannedDistrict != DistrictTypes(UINT32_MAX)) {
                const bool hasDistrict = city.GetDistricts().HasDistrict(data->bannedDistrict, true, true);
                if (!data->banAllDistrictBuildings) {
                    if (hasDistrict) {
                        ++netCities;
                    } else {
                        --netCities;
                    }
                } else {
                    if (hasDistrict) {
                        const auto & district = city.GetDistricts().GetDistrict(data->bannedDistrict, true);
                        ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > buildingList;
                        city.GetBuildings().GetBuildingsAtLocation(district->GetPlot()->GetIndex(), buildingList);
                        netCities += 2 * buildingList.size();
                        netCities -= 3;
                    } else {
                        netCities -= 3;
                    }
                }
            }
        }
    }

    analysis.ExpectedBonusValue = 50 * (netCities < 0 ? 0 : netCities);
    return true;
}

// Linux XP2 RVA 0x20e0c10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBanResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c3af0
bool AdjustBanResourceEffect::Analyze(GameModifierAnalysis & analysis,
                                      const GameEffectAnalysis::AnalysisData *,
                                      AiMapChanges &) const {
    if (!analysis.Player || analysis.Resource == static_cast<ResourceTypes>(-1)) return false;
    if (!analysis.Player->GetResources().GetAvailableResourceAmount(analysis.Resource, true)) {
        for (GameCore::Player::Instance * const & aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (aliveMajor == analysis.Player || analysis.Player->GetDiplomacy().HasAllied(aliveMajor->GetID())) continue;

            int multiplier = 100;
            if (!analysis.Player->IsAtWarWith(aliveMajor->GetID())) {
                multiplier = 25;
                if (analysis.Player->GetDiplomacy().HasDenounced(aliveMajor->GetID())) multiplier = 60;
            }

            const int numResources = aliveMajor->GetResources().GetAvailableResourceAmount(analysis.Resource, true);
            analysis.ExpectedBonusValue += numResources * multiplier;
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20c3c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityDistrictYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DistrictYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2235, 0x33, 0) DistrictYieldData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c42b0
bool AdjustCityDistrictYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const int count = analysis.City->GetDistricts().GetNumDistricts(true, true, true, false, false);
    // At zero rate XP2 branches to the final add with the count still in eax.
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(count));
    } else {
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        const auto stream = ValueManager::NormalizeYields(FixedPoint{total}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3d80
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBlockUnitEntryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BlockUnitEntryData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3483, 0x33, 0) BlockUnitEntryData;
        data->m_unit = UnitTypes(type);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c3e50
bool AdjustBlockUnitEntryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BlockUnitEntryData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (data->m_unit == static_cast<UnitTypes>(-1)) return true;

    uint unitHash = Utilities::MakeHash("UNIT_ROCK_BAND");
    const auto* const pUnitInfo = Definitions::GetUnitDefinitions().Find(unitHash);
    if (!pUnitInfo) return true;
    if (static_cast<uint>(data->m_unit) != pUnitInfo->GetCollectionIndex()) return true;

    if (!analysis.Player->IsMajor()) return true;

    int iScore = 0;
    int iDominant = 0;
    const int iStaycationers = analysis.Player->GetCulture().GetStaycationers();
    const PlayerTypes ePlayerId = analysis.Player->GetID();
    const TeamTypes ePlayerTeam = analysis.Player->GetTeam();
    for (const auto& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
        const PlayerTypes eLoopPlayerId = majorCiv->GetID();
        const TeamTypes eLoopPlayerTeam = majorCiv->GetTeam();
        int iDominantLoop = 0;
        if (ePlayerTeam != eLoopPlayerTeam && analysis.Player->GetDiplomacy().HasMet(eLoopPlayerId)) {
            int iTourists = majorCiv->GetCulture().GetTouristsTo();
            int iRockBands = majorCiv->GetStats().GetNumUnitsOfType(
                data->m_unit, MilitaryFormationTypes(0), false, false);
            if (iTourists <= iStaycationers && iRockBands > 0 && iTourists + 1000 > iStaycationers) {
                FixedPoint xRatio =
                    (FixedPoint{1000} + FixedPoint{iTourists} - FixedPoint{iStaycationers}) /
                    FixedPoint{100};
                iScore += xRatio.Ceil() * iRockBands;
                for (const auto& majorCiv2 : Player::Manager::GetInstance().GetAliveMajors()) {
                    const PlayerTypes eLoopPlayerId2 = majorCiv2->GetID();
                    const TeamTypes eLoopPlayerTeam2 = majorCiv2->GetTeam();
                    if (eLoopPlayerTeam2 != eLoopPlayerTeam &&
                        majorCiv->GetDiplomacy().HasMet(eLoopPlayerId2)) {
                        if (majorCiv->GetCulture().IsDominantOver(eLoopPlayerId2)) ++iDominantLoop;
                    }
                }
            }
        }
        if (iDominantLoop > iDominant) iDominant = iDominantLoop;
    }

    if (iScore > 0) {
        FixedPoint xAliveMajors = FixedPoint{Player::Manager::GetInstance().GetAliveMajorsCount()} - FixedPoint{1};
        if (xAliveMajors > FixedPoint{0}) {
            iScore *=
                (FixedPoint{iDominant} * FixedPoint{100} / xAliveMajors).Floor();
            auto baseValue = ValueManager::NormalizePseudoYields(
                FixedPoint{1}, GameCore::PSEUDOYIELD_TOURISM, analysis.Player,
                static_cast<PlayerTypes>(-1));
            analysis.ExpectedBonusValue +=
                (baseValue * FixedPoint{iScore}).AsInt();
        }
    }
    return true;
}

// Linux XP2 RVA 0x20c43f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityPopulationYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PopulationYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2375, 0x33, 0) PopulationYieldData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c4520
bool AdjustCityPopulationYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PopulationYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    const int count = analysis.City->GetPopulation();
    // At zero rate XP2 branches to the final add with the count still in eax.
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(count));
    } else {
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        const auto stream = ValueManager::NormalizeYields(FixedPoint{total}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4650
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityPopulationGoldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6729, 0x33, 0) PopulationGoldData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c4740
bool AdjustCityPopulationGoldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int population = analysis.City->GetPopulation();
    // The zero-rate branch jumps to the add with population still in eax.
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(population));
    } else {
        const int amount = static_cast<const PopulationGoldData*>(baseData)->m_amount;
        const auto stream = ValueManager::NormalizeYields(FixedPoint{int(unsigned(amount) * unsigned(population))}, YIELD_GOLD, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20c4870
GameEffectAnalysis::AnalysisData* AdjustCityYieldPerTerrainClassEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    YieldTerrainClassData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto improvement = processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || improvement == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2461, 0x33, 0) YieldTerrainClassData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    data->m_improvement = ImprovementTypes(improvement);
    return data;
}

// Linux XP2 RVA 0x20c49f0
bool AdjustCityYieldPerTerrainClassEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const int count = analysis.Player->GetStats().GetNumDifferentTerrainTypesForCities();
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(count));
    } else {
        const auto* data = static_cast<const YieldTerrainClassData*>(baseData);
        const int total = int(unsigned(count) * unsigned(data->m_amount));
        const auto income = ValueManager::NormalizeYields(FixedPoint{total}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20c4b20
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ExtraBoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3446, 0x33, 0) ExtraBoostData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c4c10
bool AdjustCivicBoostEffect::Analyze(GameModifierAnalysis & analysis, const AnalysisData * baseData, AiMapChanges &) const {
    const ExtraBoostData * data = static_cast<const ExtraBoostData *>(baseData);
    if (!data) return false;
    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Culture & playerCivics = analysis.Player->GetCulture();
        int curEraIndex = GameCore::Definitions::GetEraDefinitions()
            .At(static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()))
            ->GetChronologyIndex();
        for (GameCore::Definition::Civic * const & civic : GameCore::Definitions::GetCivicDefinitions()) {
            GameCore::CivicTypes civ = static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex());
            if (!playerCivics.HasCivic(civ) && !playerCivics.HasBoostBeenTriggered(civ) &&
                civic->GetEraReference()->GetChronologyIndex() <= curEraIndex) {
                ++numAvailable;
            }
        }
        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

// Linux XP2 RVA 0x20c4d20
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ExtraBoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1479, 0x33, 0) ExtraBoostData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c4e10
bool AdjustTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const ExtraBoostData* const data = static_cast<const ExtraBoostData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Techs& playerTechs = analysis.Player->GetTechs();
        const int curEraIndex = GameCore::Definitions::GetEraDefinitions()
            .At(static_cast<uint32_t>(GameCore::Game::Eras::Get().GetCurrentEra()))
            ->GetChronologyIndex();
        for (auto* const& techDef :
             GameCore::Definitions::GetTechnologyDefinitions()) {
            GameCore::TechTypes tech =
                static_cast<GameCore::TechTypes>(techDef->GetCollectionIndex());
            if (playerTechs.HasTech(tech)) continue;
            if (playerTechs.HasBoostBeenTriggered(tech)) continue;
            if (techDef->GetEraReference()->GetChronologyIndex() <= curEraIndex) {
                ++numAvailable;
            }
        }
        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

// Linux XP2 RVA 0x20c4f20
GameEffectAnalysis::AnalysisData* AdjustDiplomacyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DiplomacyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2601, 0x33, 0) DiplomacyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c5010
bool AdjustDiplomacyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20c5020
GameEffectAnalysis::AnalysisData* AdjustDistrictAmenityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictAmenityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6465, 0x33, 0) DistrictAmenityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c5110
bool AdjustDistrictAmenityEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;

    const auto* data = static_cast<const DistrictAmenityData*>(baseData);
    const auto value = ValueManager::AmenityValue(*analysis.Player, *analysis.City,
        data->m_amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c51a0
GameEffectAnalysis::AnalysisData* AdjustDistrictGreatPersonEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictGppData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("GreatPersonClassType",
                                                   Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2656, 0x33, 0) DistrictGppData;
    data->m_amount = amount;
    data->m_gppType = GreatPersonClassTypes(int(type));
    data->m_gppYieldType = PseudoYieldTypes(int(Definitions::GetGreatPersonClassDefinitions()
        .At(type)->GetPseudoYieldReference()->GetCollectionIndex()));
    return data;
}

// Linux XP2 RVA 0x20c52f0
bool AdjustDistrictGreatPersonEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    if (data->m_gppType == static_cast<GreatPersonClassTypes>(-1)) return true;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(FixedPoint{data->m_amount}, data->m_gppYieldType,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20c55b0
GameEffectAnalysis::AnalysisData* AdjustDistrictHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2717, 0x33, 0) DistrictHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c56a0
bool AdjustDistrictHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictHousingData*>(baseData);
    if (!data || !analysis.City || !analysis.Player) return false;
    const auto& growth = analysis.City->GetGrowth();
    const auto value = ValueManager::HousingModifierValue(analysis.City->GetCityBuildAI(), growth, FixedPoint{analysis.DiscountRate},
        analysis.City->GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20c5770
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldAppealEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("YieldChange", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const int requiredAppeal = processor.GetNumericValue("RequiredAppeal", 0).AsInt();
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2754, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_requiredAppeal = requiredAppeal;
    data->m_yield = YieldTypes(int(yield));
    return data;
}

// Linux XP2 RVA 0x20c5900
bool AdjustDistrictYieldAppealEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance &&
        analysis.DistrictInstance->GetPlot()->GetAppeal() >= data->m_requiredAppeal) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    } else if (analysis.Plot && analysis.Plot->GetAppeal() >= data->m_requiredAppeal) {
        analysis.Yield = data->m_yield;
        analysis.ExpectedBonusValue += data->m_amount;
    }
    return true;
}

// Linux XP2 RVA 0x20c5a50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictBaseYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2800, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5b80
bool AdjustDistrictBaseYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                  analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    } else if (analysis.Plot) {
        analysis.Yield = data->m_yield;
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(data->m_amount));
    }
    return true;
}

// Linux XP2 RVA 0x20c5c50
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictYieldChangeEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2837, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5d80
bool AdjustDistrictYieldChangeEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (analysis.DistrictInstance) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20c5e90
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictYieldModifierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldModifierData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2873, 0x33, 0) YieldModifierData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20c5fc0
bool AdjustDistrictYieldModifierEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldModifierData*>(baseData);
    if (!data) return false;
    if (!analysis.DistrictInstance) return true;
    const int current = analysis.DistrictInstance->GetYield(data->m_yield);
    const auto stream = ValueManager::NormalizeYields(FixedPoint{float(current) * (float(data->m_multiplier) * 0.01f)}, data->m_yield, nullptr);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20c60f0
GameEffectAnalysis::AnalysisData* AdjustGamePropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2913, 0x33, 0) GamePropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c6250
bool AdjustGamePropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20c6260
GameEffectAnalysis::AnalysisData* AdjustGreatPersonPtsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6349, 0x33, 0) GreatPersonData;
    data->m_amount = amount;
    data->m_greatPerson = GreatPersonClassTypes(int(type));
    return data;
}

// Linux XP2 RVA 0x20c6390
bool AdjustGreatPersonPtsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GreatPersonData*>(baseData);
    const auto& greatpersonDefs = Definitions::GetGreatPersonClassDefinitions();
    const auto pseudoYield = PseudoYieldTypes(greatpersonDefs.Find(unsigned(data->m_greatPerson))
        ->GetPseudoYieldReference()->GetCollectionIndex());
    FixedPoint bonusPoints = ValueManager::NormalizePseudoYields(
        data->m_amount, pseudoYield, analysis.Player, PlayerTypes::NO_PLAYER);
    analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountIncomeStream(
        bonusPoints, analysis.DiscountRate, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6460
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGreatPersonPtsPercentEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5345, 0x33, 0) GreatPersonData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c6550
bool AdjustGreatPersonPtsPercentEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GreatPersonData*>(baseData);
    if (!data) return false;

    const auto greatPersonClass = analysis.GreatPersonClass;
    if (analysis.Player->GetID() != analysis.Opponent) return true;

    const FixedPoint actualAmount =
        analysis.Player->GetGreatPeoplePoints().GetPointsEarnedThisTurn(greatPersonClass) *
        FixedPoint{0.01f} * FixedPoint{data->m_amount};
    const FixedPoint income = ValueManager::NormalizeYields(actualAmount, YIELD_GOLD, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c6690
GameEffectAnalysis::AnalysisData* AdjustGovernmentSlotsAllPlayersEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5386, 0x33, 0) GovernmentData;
        data->m_slotType = GovernmentSlotTypes(slot);
        data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c67c0
bool AdjustGovernmentSlotsAllPlayersEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const GovernmentData* data = static_cast<const GovernmentData*>(baseData);
    if (!data) return false;

    if (!analysis.Player || analysis.Government == GovernmentTypes(-1)) return true;

    const Player::Culture& playerCulture = analysis.Player->GetCulture();
    const GovernmentTypes ourGovt = analysis.Player->GetCulture().GetCurrentGovernment();
    FixedPoint bestValue(0);

    if (data->m_amount < 0 && analysis.Opponent == analysis.Player->GetID() &&
        ourGovt == analysis.Government) {
        analysis.ExpectedBonusValue = 0;
    } else if ((data->m_amount > 0 && analysis.Opponent == analysis.Player->GetID() &&
                ourGovt == analysis.Government) ||
               (data->m_amount < 0 && ourGovt == analysis.Government)) {
        const auto& policyDefs = Definitions::GetPolicyDefinitions();
        const auto* slot = Definitions::GetGovernmentSlotDefinitions().At(
            static_cast<unsigned int>(data->m_slotType));
        const bool isWildSlot = slot->IsAllowsAnyPolicy();
        for (const auto& policy : policyDefs) {
            const PolicyTypes policyType = PolicyTypes(policy->GetCollectionIndex());
            if (playerCulture.IsPolicyObsolete(policyType) ||
                playerCulture.IsPolicyBanned(policyType) ||
                !playerCulture.IsPolicyUnlocked(policyType) ||
                playerCulture.IsPolicyActive(policyType)) {
                continue;
            }
            if (!isWildSlot && policy->GetSlotReference()->GetCollectionIndex() !=
                                   static_cast<unsigned int>(data->m_slotType)) {
                continue;
            }
            bestValue = bestValue >
                                analysis.Player->GetCultureAI().GetValueOfPolicy(
                                    PolicyTypes(policy->GetCollectionIndex()))
                            ? bestValue
                            : analysis.Player->GetCultureAI().GetValueOfPolicy(
                                  PolicyTypes(policy->GetCollectionIndex()));
        }
    }

    const int bestValueAsInt = bestValue.AsInt();
    const int amount = data->m_amount;
    const unsigned int absoluteAmount =
        amount < 0 ? 0u - static_cast<unsigned int>(amount) : static_cast<unsigned int>(amount);
    analysis.ExpectedBonusValue = static_cast<int>(
        static_cast<unsigned int>(analysis.ExpectedBonusValue) +
        absoluteAmount * static_cast<unsigned int>(bestValueAsInt));
    return true;
}

// Linux XP2 RVA 0x20c6a30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustImprovementAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c6a40
bool AdjustImprovementAmenityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    if (!analysis.Player || !analysis.City) return false;
    const auto bonus = ValueManager::AmenityValue(*analysis.Player, *analysis.City, 1,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += bonus.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c6ad0
GameEffectAnalysis::AnalysisData* AdjustImprovementPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3094, 0x33, 0) ImprovementPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c6c30
bool AdjustImprovementPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20c6c40
GameEffectAnalysis::AnalysisData* AdjustImprovementHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ImprovementHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3116, 0x33, 0) ImprovementHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c6d30
bool AdjustImprovementHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ImprovementHousingData*>(baseData);
    if (!data || !analysis.Player || !analysis.City) return false;
    analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
        analysis.City->GetCityBuildAI(), analysis.City->GetGrowth(), analysis.DiscountRate,
        analysis.City->GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

// Linux XP2 RVA 0x20c6df0
GameEffectAnalysis::AnalysisData* AdjustDistrictCreationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictCreationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3152, 0x33, 0) DistrictCreationData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_district = DistrictTypes(int(district));
    data->m_improvement = ImprovementTypes(processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_yieldFromAppeal = processor.GetBooleanValue("YieldBasedOnAppeal", true);
    data->m_replaceImprovement = processor.GetBooleanValue("MustReplaceImprovement", true);
    return data;
}

// Linux XP2 RVA 0x20c7020
bool AdjustDistrictCreationEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const DistrictCreationData*>(baseData);
    auto cityIt = analysis.Player->GetCities().Begin();
    while (cityIt != analysis.Player->GetCities().End()) {
        const auto* plot = cityIt->GetCityBuildAI().GetBestLocationFor(data->m_district, false);
        if (plot) {
            YieldTypes yield = YieldTypes(-1);
            const int val = analysis.Player->GetDistricts().GetDistrictCreationYield(
                yield, data->m_district, plot);
            if (val > 0) {
                const FixedPoint discounted = ValueManager::DiscountFixedAmount(
                    ValueManager::NormalizeYields(FixedPoint{val}, yield, analysis.Player),
                    FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
                analysis.ExpectedBonusValue += discounted.AsInt();
            }
        }
        ++cityIt;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c71b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticBuildingFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (building == UINT32_MAX || !amount) return nullptr;
    BuildingFavorPerTurnData* data = nullptr;
    new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3207, 0x33, 0) BuildingFavorPerTurnData;
    // XP2 stores through null at 0x20c728a and 0x20c7291. Stock data supplies Favor instead.
    data->m_building = static_cast<BuildingTypes>(int(building));
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c72e0
bool AdjustDiplomaticBuildingFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BuildingFavorPerTurnData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    for (const auto& city : analysis.Player->GetCities()) {
        if (data->m_building == static_cast<BuildingTypes>(-1) || !city.GetBuildings().HasBuilding(data->m_building)) continue;
        const auto income = ValueManager::NormalizePseudoYields(
            FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, analysis.Player, static_cast<PlayerTypes>(-1));
        const auto value = ValueManager::DiscountIncomeStream(
                               income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
                           ValueManager::DiscountIncomeStream(
                               income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c74b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3245, 0x33, 0) PlayerFavorData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c75a0
bool AdjustDiplomaticFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const PlayerFavorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const FixedPoint value = ValueManager::NormalizePseudoYields(
        FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto discounted = ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7670
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3272, 0x33, 0) FavorPerTurnData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c7760
bool AdjustDiplomaticFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto& data = *static_cast<const FavorPerTurnData*>(baseData);
    const auto income = ValueManager::NormalizePseudoYields(
        FixedPoint{data.m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
                       ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7870
GameEffectAnalysis::AnalysisData* AdjustDiplomaticPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6402, 0x33, 0) DiploPointsData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c7960
bool AdjustDiplomaticPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DiploPointsData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const int required = Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
    const FixedPointT<8> baseValue = ValueManager::NormalizePseudoYields(
        FixedPoint{1}, GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT,
        analysis.Player, static_cast<PlayerTypes>(-1));

    if (analysis.Player->GetID() == analysis.Opponent) {
        if (data->m_amount > 0) {

            analysis.ExpectedBonusValue +=
                ((baseValue * FixedPoint{2}) * FixedPoint{data->m_amount}).AsInt();

            int delta = static_cast<int>(static_cast<unsigned>(required) -
                static_cast<unsigned>(analysis.Player->GetStats().GetDiplomaticVictoryPoints().Value().AsInt()) -
                static_cast<unsigned>(data->m_amount));
            delta = std::max(delta, 1);
            analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
                FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
        }
    } else if (data->m_amount < 0) {

        const auto& opponent = Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        const int opponentPoints = opponent.GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
        analysis.ExpectedBonusValue -= (baseValue * FixedPoint{data->m_amount}).AsInt();
        int delta = static_cast<int>(static_cast<unsigned>(required) -
            static_cast<unsigned>(opponentPoints) + static_cast<unsigned>(data->m_amount));
        delta = std::max(delta, 1);

        ::Types::Vector<const Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> activeEmergencies;
        Emergency::Manager::Get().GetCurrentEmergencies(activeEmergencies);
        for (const Emergency::Instance* curEmergency : activeEmergencies) {
            if (curEmergency->IsPlayerInTopScoreBracket(analysis.Opponent)) {
                delta = static_cast<int>(static_cast<unsigned>(delta) - 1u);
                delta = std::max(delta, 1);
            }
        }

        analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
            FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7ca0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustFaithDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FaithDispersalData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3364, 0x33, 0) FaithDispersalData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c7d90
bool AdjustFaithDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithDispersalData*>(baseData);
    if (!analysis.Player) return true;

    FixedPoint xNumCamps{
        static_cast<int>(analysis.Player->GetTargets().GetKnowledgeBase().NumKnownCamps())};
    FixedPoint xScore = std::min(xNumCamps, FixedPoint{5}) * FixedPoint{data->m_amount};
    FixedPoint value = ValueManager::NormalizeYields(xScore, YIELD_FAITH, analysis.Player);
    const auto discounted = ValueManager::DiscountFixedAmount(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c7ec0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGovernmentSlotsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GovernmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto slot = processor.GetDefinitionIndex("GovernmentSlotType", Definitions::GetGovernmentSlotDefinitions(),
                                                   UINT32_MAX);
    if (slot != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3402, 0x33, 0) GovernmentData;
        data->m_slotType = GovernmentSlotTypes(slot);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c7f90
bool AdjustGovernmentSlotsEffect::Analyze(GameModifierAnalysis& analysis,
                                          const GameEffectAnalysis::AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const GovernmentData*>(baseData);
    if (data == nullptr) return false;

    if (analysis.Player == nullptr) return true;

    const auto& policyDefs = Definitions::GetPolicyDefinitions();
    GameCore::FixedPoint bestValue(0);
    for (GameCore::Definition::Policy* const& policy : policyDefs) {
        if (analysis.Player->GetCulture().IsPolicyActive(
                GameCore::PolicyTypes(policy->GetCollectionIndex())))
            continue;
        if (data->m_slotType != GameCore::GovernmentSlotTypes::NO_SLOT &&
            policy->GetSlotReference()->GetCollectionIndex() !=
                static_cast<uint32>(data->m_slotType))
            continue;

        bestValue = bestValue > analysis.Player->GetCultureAI().GetValueOfPolicy(
                                      GameCore::PolicyTypes(policy->GetCollectionIndex()))
                        ? bestValue
                        : analysis.Player->GetCultureAI().GetValueOfPolicy(
                              GameCore::PolicyTypes(policy->GetCollectionIndex()));
    }

    analysis.ExpectedBonusValue += bestValue.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GOVERNOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8130
GameEffectAnalysis::AnalysisData* AdjustGovernorPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GovernorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int delta = processor.GetNumericValue("Delta", 0).AsInt();
    if (delta) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3450, 0x33, 0) GovernorData;
        data->m_amount = delta;
    }
    return data;
}

// Linux XP2 RVA 0x20c8220
bool AdjustGovernorPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const GovernorData*>(baseData);
    if (analysis.Player) {
        const Governors& playerGovernors = Governors::Get(analysis.Player->GetID());
        FixedPoint value = ValueManager::NormalizePseudoYields(
            playerGovernors.BestGovernorValue() * FixedPoint{data->m_amount},
            GameCore::PSEUDOYIELD_GOVERNOR, analysis.Player, static_cast<PlayerTypes>(-1));
        value = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8330
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGrievanceGenerationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrievanceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7021, 0x33, 0) GrievanceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c8420
bool AdjustGrievanceGenerationEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GrievanceData*>(baseData);
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    if (analysis.Player->GetID() == analysis.Opponent) {
        const auto& diplo = analysis.Player->GetDiplomacy();
        FixedPoint runningGrievances{0};
        if (data->m_amount > 0) {
            for (const auto& majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
                runningGrievances += FixedPoint{diplo.GetGrievancesFromPlayer(majorId)};
            }
        }

        if (runningGrievances > FixedPoint{0}) {
            FixedPoint grievances = ValueManager::NormalizePseudoYields(
                runningGrievances.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr),
                PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
                static_cast<PlayerTypes>(-1));
            const FixedPoint value = ValueManager::DiscountFixedAmount(
                grievances, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            grievances = value;
            analysis.ExpectedBonusValue += grievances.AsInt();
        }
    } else {
        const auto& opponent = Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        const auto& diplo = opponent.GetDiplomacy();
        if (data->m_amount < 0) {
            const int grievancesFromPlayer = diplo.GetGrievancesFromPlayer(analysis.Player->GetID());
            const FixedPoint grievances{grievancesFromPlayer};
            FixedPoint normalized = ValueManager::NormalizePseudoYields(
                grievances.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr),
                PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
                static_cast<PlayerTypes>(-1));
            const FixedPoint value = ValueManager::DiscountFixedAmount(
                normalized, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            normalized = value;
            analysis.ExpectedBonusValue += normalized.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern PseudoYieldTypes PSEUDOYIELD_WONDER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c86e0
GameEffectAnalysis::AnalysisData* AdjustGreatPersonBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto bonus = processor.GetStringValue("BonusType", nullptr);
    if (!amount || bonus.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3550, 0x33, 0) GpBonusData;
    data->m_percentageBonus = float(amount) * 0.01f;
    data->m_bonusType = GovernmentBonusTypes(Utilities::MakeHash(bonus.c_str()));
    return data;
}

// Linux XP2 RVA 0x20c8880
bool AdjustGreatPersonBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const GpBonusData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    FixedPoint expectedValue{0};

    switch (data->m_bonusType) {
    case GovernmentBonusTypes::GOVERNMENTBONUS_WONDER_CONSTRUCTION: { // 0x5953bf98, Wonder production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities()) {
            totalProduction = std::max(totalProduction, city.GetYield(YIELD_PRODUCTION));
        }
        const FixedPoint modifierBonus = ValueManager::NormalizePseudoYields(
            data->m_percentageBonus, PSEUDOYIELD_WONDER, analysis.Player, static_cast<PlayerTypes>(-1));
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            totalProduction * modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        [[fallthrough]];
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_COMBAT_EXPERIENCE: { // 0xc819e0a3, Combat experience
        const auto numUnits = analysis.Player->GetUnits().GetCount();
        const FixedPoint modifierBonus = ValueManager::NormalizePseudoYields(
            data->m_percentageBonus, PSEUDOYIELD_UNIT_COMBAT, analysis.Player, static_cast<PlayerTypes>(-1));
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus * FixedPoint{int(numUnits)} / FixedPoint{10},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        [[fallthrough]];
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_GREAT_PEOPLE: { // 0xf8705d00, Great Person generation
        for (const auto& gpClass : Definitions::GetGreatPersonClassDefinitions()) {
            const FixedPoint currentGpGeneration = analysis.Player->GetGreatPeoplePoints().GetPointsEarnedThisTurn(
                GreatPersonClassTypes(int(gpClass->GetCollectionIndex())));
            const FixedPoint bonusPoints = data->m_percentageBonus * currentGpGeneration;
            const auto pseudoYield = PseudoYieldTypes(int(gpClass->GetPseudoYieldReference()->GetCollectionIndex()));
            expectedValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizePseudoYields(
                    bonusPoints, pseudoYield, analysis.Player, static_cast<PlayerTypes>(-1)),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        }
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_ENVOYS: { // 0xe96ca959, Envoy generation
        const FixedPoint currentEnvoyGeneration = analysis.Player->GetInfluence().GetPointsPerTurn();
        const FixedPoint bonusPoints = data->m_percentageBonus * currentEnvoyGeneration;
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                bonusPoints, PSEUDOYIELD_INFLUENCE,
                analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_FAITH_PURCHASES: { // 0xc25143f9, Faith purchases
        if (analysis.Player->GetReligion().HasCreatedReligion()) {
            const FixedPoint halfFaith = std::min(analysis.Player->GetReligion().GetFaithBalance(), FixedPoint{150}) *
                FixedPoint{0.1f};
            const FixedPoint halfIncome = std::min(analysis.Player->GetReligion().GetFaithYield(), FixedPoint{100}) *
                FixedPoint{0.2f};
            expectedValue += ValueManager::DiscountFixedAmount(
                ValueManager::NormalizeYields(halfFaith, YIELD_GOLD, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            expectedValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(halfIncome, YIELD_GOLD, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        }
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_GOLD_PURCHASES: { // 0x7530bd65, Gold purchases
        const FixedPoint halfTreasury = analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.5f};
        const FixedPoint halfIncome = analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.5f};
        expectedValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(
                halfTreasury * data->m_percentageBonus, YIELD_GOLD, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(
                halfIncome * data->m_percentageBonus, YIELD_GOLD, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_UNIT_PRODUCTION: { // 0x3d5ff1a2, Unit production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities()) {
            if (city.GetBuildQueue().GetCurrentProductionUnit() != static_cast<UnitTypes>(-1))
                totalProduction += city.GetYield(YIELD_PRODUCTION);
        }
        const FixedPoint combatDesire = std::min(ValueManager::NormalizePseudoYields(
            FixedPoint{1}, PSEUDOYIELD_UNIT_COMBAT, analysis.Player, static_cast<PlayerTypes>(-1)), FixedPoint{2});
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            std::min(data->m_percentageBonus * totalProduction * combatDesire, FixedPoint{75}),
            YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_OVERALL_PRODUCTION: { // 0xc1a005d2, City production
        FixedPoint totalProduction{0};
        for (const auto& city : analysis.Player->GetCities())
            totalProduction += city.GetYield(YIELD_PRODUCTION);
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            data->m_percentageBonus * totalProduction, YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    case GovernmentBonusTypes::GOVERNMENTBONUS_DISTRICT_PROJECTS: { // 0xbcfe99b8, Project production
        FixedPoint bestCityProjectValue{0};
        FixedPoint totalProjectValue{0};
        for (const auto& city : analysis.Player->GetCities()) {
            city.GetCityBuildAI().GetBestProject(bestCityProjectValue);
            if (bestCityProjectValue > FixedPoint{0}) totalProjectValue += bestCityProjectValue;
        }
        const FixedPoint modifierBonus = ValueManager::NormalizeYields(
            data->m_percentageBonus * totalProjectValue, YIELD_PRODUCTION, analysis.Player);
        expectedValue += ValueManager::DiscountTimedIncomeStream(
            modifierBonus,
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        break;
    }
    default:
        break;
    }

    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9510
GameEffectAnalysis::AnalysisData * AdjustHappinessEffect::InitializeData(
    const GameEffects::ArgumentList & arguments) const {
    HappyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5411, 0x33, 0) HappyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9600
bool AdjustHappinessEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * data = static_cast<const HappyData *>(baseData);
    if (!data) return false;

    if (analysis.Player) {
        const auto stream = ValueManager::NormalizeYields(
            FixedPoint{data->m_amount >> 1}, GameCore::YIELD_FOOD, analysis.Player);
        const auto value =
            ValueManager::DiscountIncomeStream(
                stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9710
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustHealingFromDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DispersalHealingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2414, 0x33, 0) DispersalHealingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9800
bool AdjustHealingFromDispersalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const DispersalHealingData*>(baseData);
    if (analysis.Player) {
        const FixedPoint xHealingScore =
            (FixedPoint{data->m_amount} / FixedPoint{10}).Ceil();
        const FixedPoint xNumCamps{
            int(analysis.Player->GetTargets().GetKnowledgeBase().NumKnownCamps())};
        const FixedPoint xScore = std::min(xNumCamps, FixedPoint{5}) * xHealingScore;
        const FixedPoint value = ValueManager::NormalizePseudoYields(
            xScore, GameCore::PSEUDOYIELD_UNIT_COMBAT, analysis.Player,
            static_cast<PlayerTypes>(-1));
        const FixedPoint discounted = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += discounted.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9af0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustInfluencePointsPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    InfluenceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3850, 0x33, 0) InfluenceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9be0
bool AdjustInfluencePointsPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const InfluenceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const auto income = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<GameCore::PlayerTypes>(-1));
    const auto value =
        ValueManager::DiscountIncomeStream(
            income, GameCore::FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(
            income, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3854, 0x33, 0) TourismData;
    data->m_enable = value;
    return data;
}

// Linux XP2 RVA 0x20c9fa0
bool AdjustPlayerReligiousTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    int religiousTourism = 0;
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        religiousTourism += city.GetCulture().GetReligiousTourism();
    }

    const FixedPoint income = ValueManager::NormalizePseudoYields(
        FixedPoint{float(religiousTourism) * 0.5f}, GameCore::PSEUDOYIELD_TOURISM,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca0f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerTradeRouteFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca1e0
bool AdjustPlayerTradeRouteFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.Opponent != static_cast<PlayerTypes>(-1) &&
        analysis.Player->GetID() != analysis.Opponent) {
        const auto& tradeManager = GameCore::Trade::Manager::Get();
        const int routesToOpponent = tradeManager.CountOutgoingRoutesTo(
            analysis.Player->GetID(), analysis.Opponent);
        const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{routesToOpponent}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
                analysis.Player, static_cast<PlayerTypes>(-1)) * FixedPoint{data->m_amount},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += discounted.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca300
GameEffectAnalysis::AnalysisData* AdjustPlayerTradeRoutePlunderFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3928, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca3f0
bool AdjustPlayerTradeRoutePlunderFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    if (analysis.Player->GetID() == analysis.Opponent) return true;

    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{Player::Manager::GetInstance()
                .GetPlayer(analysis.Opponent).GetTrade().CountOutgoingRoutes()},
            GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, analysis.Player, static_cast<PlayerTypes>(-1)) *
            FixedPoint{data->m_amount} / FixedPoint{2},
        FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20ca530
GameEffectAnalysis::AnalysisData* AdjustPlayerPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3962, 0x33, 0) PlayerPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20ca690
bool AdjustPlayerPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20ca6a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PolicyAmenityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3988, 0x33, 0) PolicyAmenityData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca790
bool AdjustPolicyAmenityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyAmenityData*>(baseData);
    if (!data || !analysis.City) return false;
    analysis.ExpectedBonusValue += unsigned(ValueManager::AmenityValue(
        *analysis.Player, *analysis.City, data->m_amount, analysis.DiscountRate,
        analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

// Linux XP2 RVA 0x20ca820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PolicyHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4016, 0x33, 0) PolicyHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca910
bool AdjustPolicyHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyHousingData*>(baseData);
    if (!data || !analysis.City) return false;
    // XP2 passes the signed comparison result as the housing increment.
    analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
        analysis.City->GetCityBuildAI(), analysis.City->GetGrowth(), analysis.DiscountRate,
        analysis.City->GetPopulation(), data->m_amount > 0, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

// Linux XP2 RVA 0x20ca9d0
GameEffectAnalysis::AnalysisData* PlayerUnitStrengthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    UnitCombatStrengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4045, 0x33, 0) UnitCombatStrengthData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20caac0
bool PlayerUnitStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const UnitCombatStrengthData*>(baseData);
    if (!analysis.Unit) return true;
    if (analysis.Unit1 == static_cast<UnitTypes>(-1)) return true;
    if (analysis.Count <= 0) return true;

    const auto& opposingUnit =
        Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (opposingUnit->GetCombat() <= 0) return true;

    const float adjustedStrength =
        0.0f > (analysis.Unit->GetCombat(false) +
                Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_amount -
                opposingUnit->GetCombat())
            ? 0.0f
            : analysis.Unit->GetCombat(false) +
                  Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_amount -
                  opposingUnit->GetCombat();
    const int currentBonus = static_cast<int>(adjustedStrength * static_cast<float>(analysis.Count));
    const int cappedBonus = currentBonus < 11 ? currentBonus : 10;
    analysis.ExpectedBonusValue = analysis.ExpectedBonusValue >= cappedBonus
        ? analysis.ExpectedBonusValue
        : cappedBonus;
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cac20
GameCore::AI::GameEffectAnalysis::AnalysisData * PlayerSuzerainFavorMultiplierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SuzerainFavorMultiplierFavorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4086, 0x33, 0) SuzerainFavorMultiplierFavorData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cad10
bool PlayerSuzerainFavorMultiplierEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (baseData) {
        const auto* data = static_cast<const SuzerainFavorMultiplierFavorData*>(baseData);
        if (!analysis.Player) return true;

        const int numTributaries = analysis.Player->GetInfluence().CountTributaries();
        const auto value = ValueManager::NormalizePseudoYields(
            FixedPoint{numTributaries * data->m_amount}, PSEUDOYIELD_DIPLOMATIC_FAVOR,
            analysis.Player, static_cast<PlayerTypes>(-1));
        const auto discounted = ValueManager::DiscountTimedIncomeStream(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        return discounted.AsInt() != 0;
    }
    return false;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20caee0
bool PlayerTokenForTradeRouteEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const PlayerTokenForTradeRouteData*>(baseData);
    if (!analysis.Player) return true;

    const int estimatedTokenValueAsGold =
        analysis.Player->GetInfluence().GetPointsThreshold() * data->m_amount;
    const auto value = ValueManager::NormalizePseudoYields(
        FixedPoint{estimatedTokenValueAsGold}, PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20caf70
GameEffectAnalysis::AnalysisData* PlayerTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4162, 0x33, 0) TourismData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cb0b0
bool PlayerTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TourismData*>(baseData);
    if (!analysis.Player) return true;

    int currentCultureGeneration = 0;
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        currentCultureGeneration += city.GetCulture().GetTourism();
    }

    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(
            data->m_amount * FixedPoint{currentCultureGeneration},
            PSEUDOYIELD_TOURISM, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

// Linux XP2 RVA 0x20cb200
GameEffectAnalysis::AnalysisData* AdjustPlotYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    AdjustYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4202, 0x33, 0) AdjustYieldData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20cb330
bool AdjustPlotYieldEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const AdjustYieldData*>(baseData);
    if (!data || !analysis.Plot) return false;
    if (!analysis.Plot->IsImpassable()) {
        const auto normalBonus = ValueManager::DiscountIncomeStream(
                                     FixedPoint{data->m_amount},
                                     FixedPoint{analysis.DiscountRate},
                                     analysis.TimeHorizon) -
                                 ValueManager::DiscountIncomeStream(
                                     FixedPoint{data->m_amount},
                                     FixedPoint{analysis.DiscountRate},
                                     analysis.StartTurn);
        const auto value = ValueManager::NormalizeYields(
            normalBonus * FixedPoint{0.5f}, data->m_yield, nullptr);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb460
GameEffectAnalysis::AnalysisData* AdjustProjectProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ProjectProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4239, 0x33, 0) ProjectProductionData;
    data->m_amount = float(amount) * 0.01f;
    data->m_project = ProjectTypes(processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20cb5d0
bool AdjustProjectProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* data = static_cast<const ProjectProductionData*>(baseData);
    auto project = data->m_project != static_cast<ProjectTypes>(-1) ? data->m_project : analysis.Project;
    if (project != static_cast<ProjectTypes>(-1)) {
        if (data->m_amount > FixedPoint{0}) {
            FixedPoint bestCityProduction{0};
            if (analysis.City && analysis.City->GetBuildQueue().CanAdvance(project, true, nullptr, false)) {
                if (analysis.City->GetYield(YIELD_PRODUCTION) > bestCityProduction)
                    bestCityProduction = analysis.City->GetYield(YIELD_PRODUCTION);
            }
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    bestCityProduction * data->m_amount, YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        } else {
            FixedPoint bestCityProduction{0};
            int numCities = analysis.Player->GetCities().GetCount();
            for (GameCore::Player::Instance * const & major : Player::Manager::GetInstance().GetAliveMajors()) {
                if (major == analysis.Player) continue;
                for (const City::Instance& city : major->GetCities()) {
                    if (!city.GetBuildQueue().CanAdvance(project, true, nullptr, false)) continue;
                    if (city.GetYield(YIELD_PRODUCTION) > bestCityProduction)
                        bestCityProduction = city.GetYield(YIELD_PRODUCTION);
                }
            }
            bestCityProduction /= FixedPoint{numCities == 0 ? 1 : numCities};
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                ValueManager::NormalizeYields(
                    -bestCityProduction * data->m_amount, YIELD_PRODUCTION, analysis.Player),
                FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20cb990
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustResourcePowerGovernorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ResourcePowerGovernorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4303, 0x33, 0) ResourcePowerGovernorData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cba80
bool AdjustResourcePowerGovernorEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * const data = static_cast<const ResourcePowerGovernorData *>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        const City::Resources & cityResources = analysis.City->GetResources();
        for (auto * const pkResourceConsumptionInfo :
             Definitions::GetResource_ConsumptionDefinitions()) {
            if (pkResourceConsumptionInfo == nullptr) continue;
            if (pkResourceConsumptionInfo->GetPowerProvided() <= 0) continue;
            const auto * const pkResourceInfo = Definitions::GetResourceDefinitions().Find(
                pkResourceConsumptionInfo->GetResourceTypeHash());
            if (pkResourceInfo == nullptr) continue;
            if (cityResources.CountLocalResourceTypes(
                    static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()), true) <= 0)
                continue;

            const int iBonus = cityResources.CountLocalResourceTypes(
                static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()), true) *
                data->m_amount;
            analysis.ExpectedBonusValue += ValueManager::PowerValue(
                *analysis.Player, *analysis.City, iBonus, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbc10
GameEffectAnalysis::AnalysisData* AdjustRiverDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4642, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cbd50
bool AdjustRiverDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjustCostData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityAi = analysis.City->GetCityBuildAI();
    const auto& districtDefs = Definitions::GetDistrictDefinitions();
    FixedPoint bestValue{0};
    for (const auto& district : districtDefs) {
        const DistrictTypes districtType = static_cast<DistrictTypes>(district->GetCollectionIndex());
        const auto* plot = cityAi.GetBestLocationFor(districtType, false);
        if (!plot || !plot->IsRiver()) continue;
        const int curCost = analysis.Player->GetDistricts().GetCost(districtType);
        if (data->m_amount * FixedPoint{curCost} > bestValue)
            bestValue = data->m_amount * FixedPoint{curCost};
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbf20
GameEffectAnalysis::AnalysisData* AdjustRiverWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4399, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cc060
bool AdjustRiverWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AdjustCostData*>(baseData);

    if (analysis.City && analysis.Player) {
        const auto& cityAi = analysis.City->GetCityBuildAI();
        const auto& buildingDefs = Definitions::GetBuildingDefinitions();
        FixedPoint bestValue = 0;
        for (const auto& building : buildingDefs) {
            const auto buildingType = BuildingTypes(building->GetCollectionIndex());
            const auto* plot = cityAi.GetBestLocationFor(buildingType, nullptr, nullptr);
            if (building->IsRequiresPlacement() && plot && plot->IsRiver()) {
                const int curCost = building->GetCost();
                if (data->m_amount * curCost > bestValue) {
                    bestValue = data->m_amount * curCost;
                }
            }
        }

        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc220
GameEffectAnalysis::AnalysisData* AdjustSpaceRaceProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustSpaceRaceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4448, 0x33, 0) AdjustSpaceRaceData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cc360
bool AdjustSpaceRaceProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AdjustSpaceRaceData*>(baseData);

    if (analysis.City) {
        const auto& cityOwner = Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
        const FixedPoint spaceRaceProjectValue = ValueManager::NormalizePseudoYields(
            1, GameCore::PSEUDOYIELD_SPACE_RACE, &cityOwner, PlayerTypes::NO_PLAYER);
        const auto& buildQueue = analysis.City->GetBuildQueue();
        for (const auto& projectDef : Definitions::GetProjectDefinitions()) {
            const auto project = ProjectTypes(projectDef->GetCollectionIndex());
            if (projectDef->IsSpaceRace()) {
                if (cityOwner.GetStats().GetNumProjectsAdvanced(project) == 0) {
                    const int numTurnsToComplete = buildQueue.GetTurnsLeft(project, 0);
                    const int numTurnsToCompleteWithMod = buildQueue.GetTurnsLeft(project, data->m_amount);
                    if (numTurnsToCompleteWithMod < analysis.TimeHorizon) {
                        analysis.ExpectedBonusValue +=
                            (ValueManager::DiscountFixedAmount(spaceRaceProjectValue, analysis.DiscountRate,
                                                               numTurnsToCompleteWithMod) -
                             ValueManager::DiscountFixedAmount(spaceRaceProjectValue, analysis.DiscountRate,
                                                               numTurnsToComplete)).AsInt();
                    }
                } else {
                    analysis.ExpectedBonusValue += spaceRaceProjectValue.AsInt();
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x20cc580
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteCapacityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3241, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cc670
bool AdjustTradeRouteCapacityEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto value = ValueManager::TradeRouteValue(analysis.Player, FixedPoint{analysis.DiscountRate},
                                                      analysis.StartTurn, analysis.TimeHorizon, data->m_amount);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20cc7e0
GameEffectAnalysis::AnalysisData* AdjustTradeRouteYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4556, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    data->m_onOrigin = processor.GetBooleanValue("AffectOrigin", true);
    data->m_onDestination = processor.GetBooleanValue("AffectDestination", false);
    return data;
}

// Linux XP2 RVA 0x20cc980
bool AdjustTradeRouteYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                          AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const FixedPoint income = ValueManager::NormalizeYields(
        FixedPoint{analysis.Player->GetTrade().GetOutgoingRouteCapacity() * data->m_amount}, data->m_yield,
        analysis.Player);
    if (data->m_onOrigin) {
        const auto discounted = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += discounted.AsInt();
    } else if (data->m_onDestination && analysis.Opponent != static_cast<PlayerTypes>(-1)) {
        analysis.ExpectedBonusValue +=
            (ValueManager::DiscountTimedIncomeStream(
                 income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon) *
             FixedPoint{0.5f})
                .AsInt();
    }

    if (analysis.Opponent != static_cast<PlayerTypes>(-1)) {
        const int iAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
        if (iAliveMajors > 0) {
            analysis.ExpectedBonusValue /= iAliveMajors;
        } else {
            analysis.ExpectedBonusValue = 0;
        }
    }
    return true;
}

// Linux XP2 RVA 0x20ccb10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteYieldOtherEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4609, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20ccc40
bool AdjustTradeRouteYieldOtherEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const int amount = int(unsigned(analysis.Player->GetTrade().GetOutgoingRouteCapacity()) * unsigned(data->m_amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, analysis.Player);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ccd60
GameEffectAnalysis::AnalysisData* AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    XpData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3203, 0x33, 0) XpData;
    data->m_amount = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.01f}, YIELD_GOLD, nullptr);
    return data;
}

// Linux XP2 RVA 0x20ccec0
bool AdjustUnitXpEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const XpData* const data = static_cast<const XpData*>(baseData);
    if (analysis.Unit) {
        if (analysis.Unit->IsCombat()) {
            analysis.ExpectedBonusValue += ValueManager::DiscountIncomeStream(
                data->m_amount * FixedPoint{analysis.Unit->GetExperience().GetLevel()},
                FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon).AsInt();
        }
        return true;
    }

    if (!analysis.City) return true;

    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        data->m_amount * analysis.City->GetYield(YIELD_PRODUCTION),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20ccff0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitChargesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ChargeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5474, 0x33, 0) ChargeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cd0e0
bool AdjustUnitChargesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    if (!analysis.Unit) return true;
    if (!analysis.Player) return true;
    if (analysis.Unit->GetBuildCharges() <= 0) return true;

    const auto* data = static_cast<const ChargeData*>(baseData);
    FixedPoint bestImprovementValue{0};
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        const GameCore::AI::CityBuild& cityAi = city.GetCityBuildAI();
        const GameCore::ImprovementTypes bestImprovement = cityAi.GetBestImprovementToMake();
        const GameCore::Map::Plot::Instance* bestPlot = cityAi.GetBestLocationFor(
            bestImprovement, GameCore::ResourceTypes(-1), false);
        if (bestImprovement != GameCore::ImprovementTypes(-1) && bestPlot) {
            const FixedPoint improvementValue = cityAi.PresentValueOf(bestImprovement, bestPlot);
            bestImprovementValue = bestImprovementValue < improvementValue
                ? improvementValue : bestImprovementValue;
        }
    }

    if (bestImprovementValue > FixedPoint{0}) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            bestImprovementValue * FixedPoint{data->m_amount},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20cd2d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitBypassWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4737, 0x33, 0) BypassData;
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data;
}

// Linux XP2 RVA 0x20cd390
bool AdjustUnitBypassWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd610
GameEffectAnalysis::AnalysisData* AdjustUnitExtraMovesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    MoveData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4803, 0x33, 0) MoveData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cd700
bool AdjustUnitExtraMovesEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const MoveData* const data = static_cast<const MoveData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player) {
        FixedPoint bonus{0};
        if (analysis.Unit->GetMaxMoves() > 0) {
            const FixedPoint unitEfficiency =
                analysis.Player->GetGrandStrategicAI().GetUnitProduction().GetUnitEfficiency(
                    analysis.Unit->GetType());
            bonus = unitEfficiency * FixedPoint{data->m_amount} /
                    FixedPoint{analysis.Unit->GetMaxMoves()};
        }
        const auto value = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizeYields(bonus, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_CITY_BASE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd970
bool AdjustUnitLoyaltyDamageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const DamageData*>(baseData);
    if (analysis.Unit1 == static_cast<UnitTypes>(-1) || !analysis.Player) return true;

    const int numMajorWars = analysis.Player->GetDiplomacy().NumMajorCivWars();
    if (numMajorWars <= 0) return true;

    FixedPoint warBonus{ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{data->m_amount} / FixedPoint{100}, GameCore::PSEUDOYIELD_CITY_BASE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt()};
    warBonus *= FixedPoint{numMajorWars * 3};
    analysis.ExpectedBonusValue += warBonus.AsInt();
    return true;
}

// Linux XP2 RVA 0x20cdaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4878, 0x33, 0) AttackData;
    data->m_enable = processor.GetBooleanValue("Enable", true);
    return data;
}

// Linux XP2 RVA 0x20cdb60
bool AdjustUnitAttackWallEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdb70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitAttackWallWholeGamePromotionClassEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4900, 0x33, 0) AttackPromotionClassData;
    const bool enable = processor.GetBooleanValue("Enable", true);
    data->m_enable = enable;
    data->m_ClassTag = UnitPromotionClassTypes(processor.GetDefinitionIndex(
        "PromotionClass", Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20cdc70
bool AdjustUnitAttackWallWholeGamePromotionClassEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const AttackPromotionClassData*>(baseData);
    if (!data->m_enable) return true;
    if (data->m_ClassTag == static_cast<UnitPromotionClassTypes>(-1)) return true;

    const int numUnits = analysis.Player->GetStats().GetNumUnitsOfPromotionClass(data->m_ClassTag);
    FixedPointT<8> modifierBonus = ValueManager::NormalizePseudoYields(
        FixedPoint{numUnits}, GameCore::PSEUDOYIELD_UNIT_COMBAT,
        analysis.Player, static_cast<PlayerTypes>(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        modifierBonus, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20cdd60
GameEffectAnalysis::AnalysisData* AdjustUnitGrantExperienceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4934, 0x33, 0) XpData;
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20cde80
bool AdjustUnitGrantExperienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const XpData*>(baseData);
    if (!data) return false;

    const GameCore::UnitTypes unitType = analysis.Unit ? analysis.Unit->GetType() : analysis.Unit1;

    if (unitType != static_cast<GameCore::UnitTypes>(-1) && analysis.Player) {
        int xpNeededForLevel = analysis.Unit
            ? analysis.Unit->GetExperience().GetExperienceForNextLevel()
            : GameCore::Unit::Experience::GetExperienceForLevel(1);
        int currentLevel = analysis.Unit ? analysis.Unit->GetExperience().GetLevel() : 1;
        const FixedPoint xpValue = data->m_amount >= FixedPoint{0}
            ? std::min(data->m_amount / FixedPoint{xpNeededForLevel}, FixedPoint{1})
            : FixedPoint{1};
        const FixedPoint value = xpValue * FixedPoint{currentLevel};
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    } else if (analysis.Player) {
        for (GameCore::Definition::Unit* const& unit : GameCore::Definitions::GetUnitDefinitions()) {
            const GameCore::UnitTypes unitType = static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex());
            FixedPoint unitValue{0};
            for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
                unitValue = std::max(unitValue, city.GetCityBuildAI().CachedPresentValueOf(unitType));
            }
            if (unitValue > FixedPoint{0}) {
                const int xpNeededForLevel = GameCore::Unit::Experience::GetExperienceForLevel(1);
                const int currentLevel = 1;
                const FixedPoint xpValue = data->m_amount >= FixedPoint{0}
                    ? std::min(data->m_amount / FixedPoint{xpNeededForLevel}, FixedPoint{1})
                    : FixedPoint{1};
                const FixedPoint value = xpValue * FixedPoint{currentLevel};
                analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                    value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
            }
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce260
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    // Linux XP2 RVA 0x20df110
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4992, 0x33, 0) GameEffectAnalysis::AnalysisData;
}

// Linux XP2 RVA 0x20ce2a0
bool AdjustUnitTerrainEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Unit && !analysis.Unit->IsDelayedDeath() && analysis.Unit->GetPlot()) {
        const FixedPoint cost{
            float(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.33f};
        analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
            cost, YIELD_PRODUCTION, nullptr).AsInt();

        if (analysis.Player && analysis.Player->GetTargets().GetAreaPercentRevealed(
                analysis.Unit->GetPlot()->GetArea()->GetID()) <= 0.25f) {
            analysis.ExpectedBonusValue <<= 1;
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce3b0
GameEffectAnalysis::AnalysisData* AdjustUnitMovement::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6313, 0x33, 0) MoveData;
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20ce490
bool AdjustUnitMovement::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* const data = static_cast<const MoveData*>(baseData);
    if (analysis.Unit && !analysis.Unit->IsDelayedDeath() && analysis.Unit->IsCombat() &&
        analysis.Unit->GetPlot()) {
        FixedPoint cost = data->m_amount * 0.33f * analysis.Player->GetUnits().GetCost(analysis.Unit->GetType());
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue,
            ValueManager::NormalizePseudoYields(
                cost, GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)).AsInt());
    } else if (analysis.City) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                analysis.City->GetYield(GameCore::YIELD_PRODUCTION) * FixedPoint{data->m_amount},
                GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce640
GameEffectAnalysis::AnalysisData* AdjustUnitUpgradeDiscountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DiscountData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5050, 0x33, 0) DiscountData;
    data->m_amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20ce770
bool AdjustUnitUpgradeDiscountEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const DiscountData*>(baseData);
    if (!data) return false;
    if (analysis.Player) {
        for (const auto& unit : analysis.Player->GetUnits()) {
            if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(&unit, true, nullptr)) {
                int upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(&unit);
                FixedPoint discount = data->m_amount * upgradeCost;
                analysis.ExpectedBonusValue +=
                    (ValueManager::NormalizeYields(discount, GameCore::YIELD_GOLD, analysis.Player) * 0.75f).AsInt();
            }
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce8f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustSeeThroughEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5084, 0x33, 0) AnalysisData;
}

// Linux XP2 RVA 0x20ce930
bool AdjustSeeThroughEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Unit) {
        const FixedPoint cost{
            float(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.25f};
        analysis.ExpectedBonusValue += ValueManager::NormalizeYields(
            cost, YIELD_PRODUCTION, nullptr).AsInt();

        if (analysis.Player && analysis.Player->GetTargets().GetAreaPercentRevealed(
                analysis.Unit->GetPlot()->GetArea()->GetID()) > 0.75f) {
            analysis.ExpectedBonusValue <<= 1;
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cea20
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustIgnoreZocEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5112, 0x33, 0) IgnoreData;
    data->m_ignore = processor.GetBooleanValue("Ignore", true);
    return data;
}

// Linux XP2 RVA 0x20ceae0
bool AdjustIgnoreZocEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const IgnoreData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && !analysis.Unit->IgnoresZOC() && data->m_ignore) {
        const int cost = analysis.Player->GetUnits().GetCost(analysis.Unit->GetType());
        const float costAsFloat = static_cast<float>(cost);
        const float discount = Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(
                FixedPoint{discount * costAsFloat}, GameCore::YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cec00
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustParadropEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5144, 0x33, 0) ParadropData;
    data->m_paradrop = processor.GetBooleanValue("CanDrop", false);
    return data;
}

// Linux XP2 RVA 0x20cecc0
bool AdjustParadropEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ParadropData*>(baseData);
    if (!data) return false;

    if (analysis.Unit1 != UnitTypes::NO_UNIT && analysis.Player && data->m_paradrop && analysis.Unit) {
        const int baseMovement = 9 - Definitions::GetUnitDefinitions()
            .At(static_cast<unsigned int>(analysis.Unit1))->GetBaseMoves();
        const float movementFactor = static_cast<float>(baseMovement) * 0.33f;
        const FixedPoint cost =
            static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * movementFactor;
        analysis.ExpectedBonusValue += ValueManager::NormalizePseudoYields(
            cost, GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cedd0
GameEffectAnalysis::AnalysisData* AdjustUnitMaintenanceDiscount::InitializeData(const GameEffects::ArgumentList& arguments) const {
    MaintenanceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5178, 0x33, 0) MaintenanceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ceec0
bool AdjustUnitMaintenanceDiscount::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const MaintenanceData*>(baseData);
    if (!data) return false;
    if (analysis.Player) {
        const auto& unitDefs = GameCore::Definitions::GetUnitDefinitions();
        FixedPoint amountSaved(0);
        for (const GameCore::Unit::Instance& unit : analysis.Player->GetUnits().GetList()) {
            amountSaved += FixedPoint{data->m_amount <
                    unitDefs.At(static_cast<unsigned int>(unit.GetType()))->GetMaintenance()
                ? data->m_amount
                : unitDefs.At(static_cast<unsigned int>(unit.GetType()))->GetMaintenance()};
        }
        amountSaved = ValueManager::NormalizeYields(amountSaved, GameCore::YIELD_GOLD, nullptr);
        const FixedPoint value =
            ValueManager::DiscountIncomeStream(
                amountSaved, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                amountSaved, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf0e0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustMoveAndAttackEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5214, 0x33, 0) AttackData;
    data->m_enable = processor.GetBooleanValue("CanAttack", true);
    return data;
}

// Linux XP2 RVA 0x20cf1a0
bool AdjustMoveAndAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const AttackData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && !analysis.Unit->GetCanAttackAfterMoving() && data->m_enable) {
        const float bonus = static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) *
            Context::Globals::GetParameters()->AI_ZONE_OF_CONTROL_DISCOUNT();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

// Linux XP2 RVA 0x20cf2c0
GameEffectAnalysis::AnalysisData* AdjustInvalidTerrainEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TerrainData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto terrain = processor.GetDefinitionIndex(
        "TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    if (terrain != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5250, 0x33, 0) TerrainData;
        data->m_terrain = TerrainTypes(int(terrain));
    }
    return data;
}

// Linux XP2 RVA 0x20cf390
bool AdjustInvalidTerrainEffect::Analyze(GameModifierAnalysis&,
    const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf3a0
GameEffectAnalysis::AnalysisData* AdjustUnitProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    UnitProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (type != UINT32_MAX && amount != 0) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5278, 0x33, 0) UnitProductionData;
        data->m_multiplier = float(amount) * 0.01f;
        data->m_unit = UnitTypes(int(type));

        if (Definitions::GetUnitDefinitions().At(type)->GetPrereqTechReference()) {
            data->m_requiredTech = TechTypes(Definitions::GetUnitDefinitions().At(type)->GetPrereqTechReference()->GetCollectionIndex());
        } else {
            data->m_requiredTech = TechTypes::NO_TECH;
        }
    }
    return data;
}

// Linux XP2 RVA 0x20cf560
bool AdjustUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis,
    const AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const UnitProductionData*>(baseData);
    const int cost = analysis.Player->GetUnits().GetCost(data->m_unit);
    (void)cost;

    for (const auto& city : analysis.Player->GetCities().GetList()) {
        if (analysis.City && analysis.City != &city) continue;

        const int turnsToBuildWithout = city.GetBuildQueue().GetTurnsLeft(
            data->m_unit, GameCore::MilitaryFormationTypes(0), FixedPoint{0});
        (void)turnsToBuildWithout;
        const int turnsToBuildWith = city.GetBuildQueue().GetTurnsLeft(
            data->m_unit, GameCore::MilitaryFormationTypes(0), data->m_multiplier);
        int endTurn = analysis.TimeHorizon;
        if (analysis.StartTurn + turnsToBuildWith < analysis.TimeHorizon) endTurn = analysis.StartTurn + turnsToBuildWith;

        const auto& cityAi = city.GetCityBuildAI();
        const auto baseOdds = cityAi.OddsOfBuilding(data->m_unit, analysis.TimeHorizon);
        auto perTurnBonus = baseOdds * cityAi.GetCityYield(GameCore::YIELD_PRODUCTION) * data->m_multiplier;
        const FixedPoint normalBonus =
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, endTurn) -
            ValueManager::DiscountIncomeStream(
                perTurnBonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue +=
            ValueManager::NormalizeYields(normalBonus, GameCore::YIELD_PRODUCTION, nullptr).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitPurchaseCostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    UnitPurchaseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2247, 0x33, 0) UnitPurchaseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cf910
bool AdjustUnitPurchaseCostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const UnitPurchaseData*>(baseData);
    FixedPoint expectedValue{0};
    const FixedPoint halfTreasury =
        analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.25f};
    const FixedPoint halfIncome =
        analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.25f};

    expectedValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(
            halfTreasury * FixedPoint{data->m_amount}, YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    expectedValue += ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(
            halfIncome * FixedPoint{data->m_amount}, YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

// Linux XP2 RVA 0x20cfb00
GameEffectAnalysis::AnalysisData* AdjustUnitPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5386, 0x33, 0) UnitPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20cfc60
bool AdjustUnitPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfc70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitRockBandTourismBomValuePeaceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    RockBandPeaceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3360, 0x33, 0) RockBandPeaceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cfd60
bool AdjustUnitRockBandTourismBomValuePeaceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const RockBandPeaceData*>(baseData);

    if (analysis.Unit && analysis.Player) {
        uint unitHash = Utilities::MakeHash("UNIT_ROCK_BAND");
        const auto* const pUnitInfo = Definitions::GetUnitDefinitions().Find(unitHash);
        if (pUnitInfo) {
            FixedPoint xNumRockBands = analysis.Player->GetStats().GetNumUnitsOfType(
                static_cast<UnitTypes>(pUnitInfo->GetCollectionIndex()),
                MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
            int iTargets = 0;
            const TeamTypes ePlayerTeam = analysis.Player->GetTeam();

            for (const auto& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
                const PlayerTypes eLoopPlayerId = majorCiv->GetID();
                const TeamTypes eLoopPlayerTeam = majorCiv->GetTeam();
                if (ePlayerTeam != eLoopPlayerTeam && analysis.Player->GetDiplomacy().HasMet(eLoopPlayerId)) {
                    if (!analysis.Player->GetCulture().IsDominantOver(eLoopPlayerId) &&
                        !majorCiv->GetDiplomacy().IsAtWarWithAnyMajorCiv()) {
                        ++iTargets;
                    }
                }
            }

            FixedPoint xMultiplier = std::min(FixedPoint{iTargets}, xNumRockBands);
            FixedPoint xTourismWonders = Rules::Tourism::GetTourismBombValueWonders();
            const int iScore = (xTourismWonders * xMultiplier * FixedPoint{data->m_amount} / FixedPoint{100}).Ceil();
            FixedPoint value = ValueManager::NormalizePseudoYields(
                iScore, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, PlayerTypes::NO_PLAYER);
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                value, analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0020
GameEffectAnalysis::AnalysisData* AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    MoveData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5474, 0x33, 0) MoveData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d0110
bool AdjustUnitSeaMovesEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const MoveData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && analysis.Unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        float bonus = 0.0f;
        if (analysis.Unit->GetMaxMoves() > 0) {
            bonus = (static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.5f) * static_cast<float>(data->m_amount);
            bonus /= static_cast<float>(analysis.Unit->GetMaxMoves());
        }
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0250
GameEffectAnalysis::AnalysisData* AdjustUnitSightEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    SightData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5511, 0x33, 0) SightData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d0340
bool AdjustUnitSightEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const SightData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player) {
        const float bonus = static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.25f *
            static_cast<float>(data->m_amount) / static_cast<float>(analysis.Unit->GetSightRange());
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0450
GameEffectAnalysis::AnalysisData* AdjustWmdCountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    WmdData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("Type", Definitions::GetWMDDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5546, 0x33, 0) WmdData;
    data->m_amount = amount;
    data->m_bombType = WMDTypes(type);
    return data;
}

// Linux XP2 RVA 0x20d0580
bool AdjustWmdCountEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const WmdData* data = static_cast<const WmdData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Player->GetWMDs().GetAllWMDCounts() > 2) return true;

    const int blastRadius = Definitions::GetWMDDefinitions()
        .At(static_cast<unsigned int>(data->m_bombType))->GetBlastRadius();
    FixedPoint bombValue = ValueManager::NormalizePseudoYields(
        FixedPoint{blastRadius * blastRadius}, GameCore::PSEUDOYIELD_NUCLEAR_WEAPON,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const int numWmds = analysis.Player->GetWMDs().GetAllWMDCounts();
    bombValue /= FixedPoint{(numWmds + 1) * (numWmds + 1)};

    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bombValue * FixedPoint{data->m_amount}, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d06c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DistrictFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (district == UINT32_MAX || feature == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5586, 0x33, 0) DistrictFeatureData;
    data->m_district = DistrictTypes(int(district));
    data->m_feature = FeatureTypes(int(feature));
    return data;
}

// Linux XP2 RVA 0x20d07e0
bool AdjustDistrictFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (!analysis.Player) return true;
    const auto& cityAi = analysis.City->GetCityBuildAI();
    if (analysis.City->GetDistricts().GetDistrict(data->m_district, false)) return true;
    if (cityAi.GetBestLocationFor(data->m_district, false)) return true;
    if (!cityAi.HasFeature(data->m_feature, false, true)) return true;
    const int bonus = ValueManager::DiscountFixedAmount(
        FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    analysis.ExpectedBonusValue += bonus;
    return true;
}

// Linux XP2 RVA 0x20d08d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustWonderFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    WonderFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (feature != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5630, 0x33, 0) WonderFeatureData;
        data->m_feature = FeatureTypes(int(feature));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d09a0
bool AdjustWonderFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const WonderFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    if (build.HasFeature(data->m_feature, false, true)) {
        const auto value = ValueManager::DiscountFixedAmount(
            FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20d0a50
GameEffectAnalysis::AnalysisData* AssignCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5671, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d0c80
bool AssignCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20d0c90
GameEffectAnalysis::AnalysisData* AssignDistrictPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5701, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();
        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d0ec0
bool AssignDistrictPropertyEffect::Analyze(
    GameModifierAnalysis&, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20d0ed0
GameEffectAnalysis::AnalysisData* AssignGamePropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5791, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1100
bool AssignGamePropertyEffect::Analyze(
    GameModifierAnalysis&, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20d1110
GameEffectAnalysis::AnalysisData* AssignPlayerPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5761, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1340
bool AssignPlayerPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20d1350
GameEffectAnalysis::AnalysisData* AssignUnitPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5791, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1580
bool AssignUnitPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d17f0
GameCore::AI::GameEffectAnalysis::AnalysisData * DisableGrievanceDecayEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrievanceDecayData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Disable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8031, 0x33, 0) GrievanceDecayData;
    data->m_disable = value;
    return data;
}

// Linux XP2 RVA 0x20d18c0
bool DisableGrievanceDecayEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!analysis.Player) return true;

    int totalGrievancesGenerated = 0;
    for (const auto* major : Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetID() == analysis.Player->GetID()) continue;
        totalGrievancesGenerated +=
            major->GetDiplomacy().GetGrievancesFromPlayer(analysis.Player->GetID());
    }

    if (totalGrievancesGenerated > 0 &&
        static_cast<const GrievanceDecayData*>(baseData)->m_disable) {
        FixedPoint value = ValueManager::NormalizePseudoYields(
            FixedPoint{totalGrievancesGenerated}, PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
            static_cast<PlayerTypes>(-1));
        value = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d1a30
GameCore::AI::GameEffectAnalysis::AnalysisData * EnableUnitFaithPurchaseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto tag = processor.GetStringValue("Tag", nullptr);
    if (tag.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5910, 0x33, 0) UnitTagData;
    data->m_tag = tag.c_str();
    return data;
}

// Linux XP2 RVA 0x20d1b70
bool EnableUnitFaithPurchaseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(1));
    return true;
}

// Linux XP2 RVA 0x20d1c90
GameEffectAnalysis::AnalysisData* FeatureAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    FeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || feature == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5962, 0x33, 0) FeatureData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_feature = FeatureTypes(int(feature));
    data->m_district = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d1e50
bool FeatureAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const FeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (!analysis.City->GetCityBuildAI().HasFeature(data->m_feature, true, true)) return true;

    const auto* district = analysis.City->GetDistricts().GetDistrict(data->m_district, false);
    if (district) {
        const HEXVec_i location(district->GetLocation().x, district->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numNeighbors = 0;
        // Linux XP2 RVA 0x20dc8e0
        auto checkFeatureFcn = [&map, &numNeighbors, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetFeatureType() == data->m_feature) ++numNeighbors;
        };
        Hex::EnumerateNeighborhood(location, 1, checkFeatureFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numNeighbors * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    } else {
        const HEXVec_i location(analysis.City->GetLocation().x, analysis.City->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numTiles = 0;
        // Linux XP2 RVA 0x20dc950
        auto checkFeatureFcn = [&map, &numTiles, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetFeatureType() == data->m_feature) ++numTiles;
        };
        Hex::EnumerateNeighborhood(location, 3, checkFeatureFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numTiles * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d24b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorCopyStrategicsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d24c0
bool GovernorCopyStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const auto& playerResources = cityPlayer.GetResources();
    for (auto* const& resource : GameCore::Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceTypeHash() != 0xc163880au) continue;
        if (playerResources.GetResourceAmount(
                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()),
                GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 0)
            continue;

        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player,
            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), 1,
            FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d2610
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorGrantEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6072, 0x33, 0) EnvoysData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d2700
bool GovernorGrantEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const int tokens = data->m_amount;
    analysis.ExpectedBonusValue += ValueManager::InfluenceValue(
        tokens, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, otherPlayer, &otherPlayer.GetDiplomaticAI().GetInfluenceModifiers()).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d27e0
GameEffectAnalysis::AnalysisData* GovernorIncreaseEnvoysEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    EnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6104, 0x33, 0) EnvoysData;
    data->m_amount = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20d2920
bool GovernorIncreaseEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& otherPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const int currentInfluence =
        otherPlayer.GetInfluence().GetTokensReceived(analysis.Player->GetID());
    const int extraTokens =
        (data->m_amount * FixedPoint(currentInfluence)).AsInt();
    analysis.ExpectedBonusValue += ValueManager::InfluenceValue(
        extraTokens, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, otherPlayer, &otherPlayer.GetDiplomaticAI().GetInfluenceModifiers()).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d2a50
GameEffectAnalysis::AnalysisData* GrantAbilityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    AbilityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("AbilityType", Definitions::GetUnitAbilityDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6138, 0x33, 0) AbilityData;
        const auto& ability = Definitions::GetUnitAbilityDefinitions().At(type);
        data->m_subModifiers.reserve(ability->GetUnitAbilityModifierCollection().GetCount());
        for (const auto& row : ability->GetUnitAbilityModifierCollection()) {
            if (row) {
                const auto definition = Context::Globals::GetGame()->GetGameEffects()
                    ->GetModifierSystem().GetModifierDefinition(row->GetModifierId());
                if (definition) {
                    data->m_subModifiers.push_back();
                    Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer().InitializeModifierAnalysis(
                        definition, data->m_subModifiers.back());
                }
            }
        }
    }
    return data;
}

// Linux XP2 RVA 0x20d2cb0
bool GrantAbilityEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AbilityData*>(baseData);
    GameModifierAnalysis newModifierAnalysis(analysis);
    GameEffectAnalyzer& kAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
    for (const auto& modifier : data->m_subModifiers) {
        AiMapChanges changes;
        if (kAnalyzer.AnalyzeModifier(newModifierAnalysis, modifier, changes))
            analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(newModifierAnalysis.ExpectedBonusValue));
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d2da0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantAllTechBoostByEra::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EraData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto start = processor.GetDefinitionIndex("StartEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3924, 0x33, 0) EraData;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

// Linux XP2 RVA 0x20d2ec0
bool GrantAllTechBoostByEra::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const EraData* const data = static_cast<const EraData*>(baseData);
    if (!analysis.Player) return true;

    const auto& eraDefinitions = Definitions::GetEraDefinitions();
    const auto* const& startEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_startEra));
    const auto* const& endEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_endEra));
    const Player::Techs& playerTechs = analysis.Player->GetTechs();
    FixedPoint bonus{0};
    if (startEraDef && endEraDef) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEraDef->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEraDef->GetChronologyIndex()) continue;
            for (const auto* const& tech : era->GetTechCollectionReference()) {
                if (!tech) continue;
                if (!Boost::Manager::HasBoost(tech)) continue;
                const TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
                if (playerTechs.HasTech(techType)) continue;
                if (playerTechs.HasBoostBeenTriggered(techType)) continue;
                for (const auto* const& boost : tech->GetBoostCollectionReference()) {
                    if (!boost) continue;
                    FixedPoint boostValue{Boost::Manager::GetBoostValue(boost)};
                    bonus += boostValue;
                }
            }
        }
    }

    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(bonus, YIELD_SCIENCE, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d3150
GameEffectAnalysis::AnalysisData* AdjustBarbarianCombatEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    CombatAdjustmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount != 0) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6263, 0x33, 0) CombatAdjustmentData;
        const float scaling = Context::Globals::GetParameters()->COMBAT_POWER_SCALING();
        data->m_multiplier = std::exp(scaling * float(amount));
    }
    return data;
}

// Linux XP2 RVA 0x20d32a0
bool AdjustBarbarianCombatEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CombatAdjustmentData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    if (!analysis.Unit->GetPlot() || !analysis.Unit->IsCombat()) return true;

    const CivKnowledge& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* unitArea = analysis.Unit->GetPlot()->GetArea();
    const Player::Manager& playerManager = Player::Manager::GetInstance();
    FixedPoint barbarianStrength{0};
    for (const PlayerTypes& babarians : playerManager.GetAliveBarbarianIDs()) {
        barbarianStrength += FixedPoint{
            playerKnowledge.GetArmyStrength(babarians, unitArea, nullptr, 10)};
    }
    const FixedPoint myStrength{
        playerKnowledge.GetArmyStrength(analysis.Player->GetID(), unitArea, nullptr, 10)};
    if (myStrength < barbarianStrength) {
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            data->m_multiplier, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d3470
GameEffectAnalysis::AnalysisData* AdjustBuildingHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    HousingAdjustmentData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6313, 0x33, 0) HousingAdjustmentData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3560
bool AdjustBuildingHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const HousingAdjustmentData*>(baseData);
    if (!data) return false;
    if (analysis.City) {
        const auto& cityAi = analysis.City->GetCityBuildAI();
        const auto& cityGrowth = analysis.City->GetGrowth();
        analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
            cityAi, cityGrowth, analysis.DiscountRate, analysis.City->GetPopulation(),
            data->m_amount, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20d38f0
GameEffectAnalysis::AnalysisData* AdjustPlayerBuffUnitProductionYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ProductionYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1395, 0x33, 0) ProductionYieldData;
        data->yieldType = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3a20
bool AdjustPlayerBuffUnitProductionYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionYieldData*>(baseData);
    if (!data) return false;

    auto yieldType = data->yieldType;
    if (yieldType == static_cast<YieldTypes>(-1)) {
        yieldType = analysis.Yield;
        if (yieldType == static_cast<YieldTypes>(-1)) return false;
    }

    if (data->m_amount > 0 && analysis.Player &&
        analysis.Player->GetID() == analysis.Opponent) {
        const FixedPoint perTurnValue = ValueManager::NormalizeYields(
            analysis.Player->GetStats().GetYield(yieldType, true).ScaleByPercentage(
                FixedPoint{data->m_amount}, nullptr),
            yieldType, analysis.Player) * FixedPoint{0.5f};
        const auto value = ValueManager::DiscountTimedIncomeStream(
            perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }

    if (data->m_amount < 0) {
        if (analysis.Player && analysis.Player->GetID() == analysis.Opponent) return true;

        FixedPoint perTurnValue = ValueManager::NormalizeYields(
            GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent)
                .GetStats().GetYield(yieldType, true).ScaleByPercentage(
                    FixedPoint{data->m_amount}, nullptr),
            yieldType, analysis.Player);

        if (analysis.Player && analysis.Player->GetDiplomacy().IsAtWarWith(analysis.Opponent)) {
            if (analysis.Player &&
                analysis.Player->GetStats().GetMilitaryStrength(
                    static_cast<GameCore::DomainTypes>(-1), yieldType != static_cast<YieldTypes>(2)) >
                    GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent)
                        .GetStats().GetMilitaryStrength(
                            static_cast<GameCore::DomainTypes>(-1), yieldType != static_cast<YieldTypes>(2))) {
                perTurnValue *= FixedPoint{2};
            } else {
                perTurnValue *= FixedPoint{0.25f};
            }
        } else {
            perTurnValue *= FixedPoint{0.33f};
        }

        const auto value = ValueManager::DiscountTimedIncomeStream(
            perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue = std::max(analysis.ExpectedBonusValue, value.AsInt());
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x20d3d30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustEraScoreCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EraScoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1395, 0x33, 0) EraScoreData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d3e20
bool AdjustEraScoreCivicBoostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges &) const {
    const EraScoreData *const data = static_cast<const EraScoreData *>(baseData);
    if (data == nullptr) return false;

    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Culture & playerCivics = analysis.Player->GetCulture();
        int curEraIndex = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()))->GetChronologyIndex();

        for (const auto & civic : GameCore::Definitions::GetCivicDefinitions()) {
            GameCore::CivicTypes civ = static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex());
            if (playerCivics.HasCivic(civ)) continue;
            if (playerCivics.HasBoostBeenTriggered(civ)) continue;
            if (civic->GetEraReference()->GetChronologyIndex() <= curEraIndex) ++numAvailable;
        }

        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

// Linux XP2 RVA 0x20d3f30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustEraScoreTechBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    EraScoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3924, 0x33, 0) EraScoreData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d4020
bool AdjustEraScoreTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const EraScoreData* const data = static_cast<const EraScoreData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.DiscountRate == 0.0f) {
        int numAvailable = 0;
        const GameCore::Player::Techs& playerTechs = analysis.Player->GetTechs();
        const int curEraIndex = GameCore::Definitions::GetEraDefinitions()
            .At(static_cast<uint32_t>(GameCore::Game::Eras::Get().GetCurrentEra()))
            ->GetChronologyIndex();
        for (auto* const& techDef :
             GameCore::Definitions::GetTechnologyDefinitions()) {
            GameCore::TechTypes tech =
                static_cast<GameCore::TechTypes>(techDef->GetCollectionIndex());
            if (playerTechs.HasTech(tech)) continue;
            if (playerTechs.HasBoostBeenTriggered(tech)) continue;
            if (techDef->GetEraReference()->GetChronologyIndex() <= curEraIndex) {
                ++numAvailable;
            }
        }
        analysis.ExpectedBonusValue += numAvailable;
    }
    return true;
}

// Linux XP2 RVA 0x20d4130
GameEffectAnalysis::AnalysisData* AdjustPlayerResourceStockpileCapEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    StockpileData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4642, 0x33, 0) StockpileData;
        data->m_amount = amount;
        data->m_resource = ResourceTypes(processor.GetDefinitionIndex("ResourceType",
            Definitions::GetResourceDefinitions(), UINT32_MAX));
    }
    return data;
}

// Linux XP2 RVA 0x20d4260
bool AdjustPlayerResourceStockpileCapEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const StockpileData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (!analysis.City) return true;

    const auto& cityAi = analysis.City->GetCityBuildAI();
    FixedPoint bestValue(0);
    const ResourceTypes resourceType = data->m_resource;
    if (resourceType != static_cast<ResourceTypes>(-1)) {
        const auto* resource = Definitions::GetResourceDefinitions().At(static_cast<uint32>(data->m_resource));
        for (const Definition::Unit* const& unitDef : resource->GetStrategicUnitCollection()) {
            const auto value = cityAi.PresentValueOf(static_cast<UnitTypes>(unitDef->GetCollectionIndex()));
            bestValue = bestValue < value ? value : bestValue;
        }
    } else {
        for (Definition::Resource* const& resource : Definitions::GetResourceDefinitions()) {
            for (const Definition::Unit* const& unitDef : resource->GetStrategicUnitCollection()) {
                const auto value = cityAi.PresentValueOf(static_cast<UnitTypes>(unitDef->GetCollectionIndex()));
                bestValue = bestValue < value ? value : bestValue;
            }
        }
    }

    analysis.ExpectedBonusValue += bestValue.AsInt();
    return true;
}

// Linux XP2 RVA 0x20d4670
GameEffectAnalysis::AnalysisData* AdjustExtraUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    ExtraUnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6655, 0x33, 0) ExtraUnitData;
    data->m_extraCopies = amount;
    data->m_unit = UnitTypes(type);
    return data;
}

// Linux XP2 RVA 0x20d47a0
bool AdjustExtraUnitEffect::Analyze(GameModifierAnalysis& analysis,
                                    const GameEffectAnalysis::AnalysisData* baseData,
                                    AiMapChanges&) const {
    const ExtraUnitData* data = static_cast<const ExtraUnitData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Unit->GetType() == data->m_unit) {
        analysis.ExpectedBonusValue +=
            data->m_extraCopies * analysis.Player->GetUnits().GetCost(data->m_unit);
    } else if (analysis.City) {
        analysis.ExpectedBonusValue +=
            data->m_extraCopies * analysis.Player->GetUnits().GetCost(data->m_unit);
    }
    return true;
}

// Linux XP2 RVA 0x20d4840
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantBuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6694, 0x33, 0) GrantBuildingData;
        data->m_building = BuildingTypes(int(building));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d4910
bool GrantBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantBuildingData*>(baseData);
    if (!analysis.City) return true;
    if (analysis.City->GetBuildings().HasBuilding(data->m_building)) return true;

    const auto& buildQueue = analysis.City->GetBuildQueue();
    if (buildQueue.CanConstruct(data->m_building, false, PlotCoord{}, nullptr, false, false,
                                false, false, false)) {
        analysis.ExpectedBonusValue += Definitions::GetBuildingDefinitions()
                                           .At(static_cast<unsigned int>(data->m_building))->GetCost();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d49c0
GameEffectAnalysis::AnalysisData* GrantInfluenceWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6729, 0x33, 0) GrantInfluenceData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d4ab0
bool GrantInfluenceWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantInfluenceData*>(baseData);
    const int numInfluenceGained = static_cast<int>(
        static_cast<unsigned int>(data->m_amount) *
        static_cast<unsigned int>(analysis.Player->GetInfluence().GetPointsThreshold()));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{numInfluenceGained}, PSEUDOYIELD_INFLUENCE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d4b70
GameEffectAnalysis::AnalysisData* GrantCityYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantCityYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("UnitProductionPercent", 0).AsInt();
    if (amount <= 0) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6760, 0x33, 0) GrantCityYieldData;
    data->m_unitCostPercentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20d4ce0
bool GrantCityYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantCityYieldData*>(baseData);
    if (!analysis.City || !analysis.Player) return true;

    const UnitProduction& unitProduction = analysis.Player->GetGrandStrategicAI().GetUnitProduction();
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    int bestCost = 0;
    for (const UnitEfficiencyInfo& unit : unitProduction) {
        const int cost = unitDefs.At(static_cast<unsigned int>(unit.UnitType))->GetCost();
        bestCost = cost < bestCost ? bestCost : cost;
    }

    FixedPoint bonus = data->m_unitCostPercentage * FixedPoint{bestCost};
    FixedPoint bonusValue = ValueManager::NormalizeYields(bonus, data->m_yield, nullptr);
    (void)bonusValue;
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bonus * FixedPoint{0.1f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d4e50
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantCombatAdjacencyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantAdjacencyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6804, 0x33, 0) GrantAdjacencyData;
    data->m_enable = value;
    return data;
}

// Linux XP2 RVA 0x20d4f20
bool GrantCombatAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GrantAdjacencyData*>(baseData);
    if (data->m_enable && analysis.Player) {
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountTimedIncomeStream(
            analysis.Player->GetStats().GetMilitaryStrength(DomainTypes::NO_DOMAIN, false),
            analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20d4fd0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantGreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6836, 0x33, 0) GrantGreatPersonData;
        data->m_gpClass = GreatPersonClassTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d50a0
bool GrantGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantGreatPersonData*>(baseData);
    FixedPoint pointCost{0};
    const auto gpPointsUsed = static_cast<PseudoYieldTypes>(
        Definitions::GetGreatPersonClassDefinitions()
            .At(static_cast<unsigned int>(data->m_gpClass))->GetCollectionIndex());

    if (analysis.Player) {
        const Game::GreatPeople& timeline = Game::GreatPeople::Get();
        const GreatPersonIndividualTypes gpAvailable =
            timeline.GetAvailablePersonByClass(data->m_gpClass);
        if (gpAvailable != static_cast<GreatPersonIndividualTypes>(-1) &&
            timeline.CanEverEarnIndividual(analysis.Player->GetID(), gpAvailable, nullptr)) {
            pointCost = timeline.GetRecruitCost(analysis.Player->GetID(), gpAvailable);
        }
    }

    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            pointCost, gpPointsUsed, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d51c0
GameEffectAnalysis::AnalysisData* GrantFreeResourceExtractionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    FreeResourceExtractionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount || resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7713, 0x33, 0) FreeResourceExtractionData;
    data->m_amount = amount;
    data->m_resource = ResourceTypes(resource);
    return data;
}

// Linux XP2 RVA 0x20d52f0
bool GrantFreeResourceExtractionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;
    const auto* const data = static_cast<const FreeResourceExtractionData*>(baseData);
    const City::Resources& cityResources = analysis.City->GetResources();
    if (cityResources.CountLocalResourceTypes(data->m_resource, true) > 0) {
        const int iBonus = cityResources.CountLocalResourceTypes(data->m_resource, true) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, data->m_resource, iBonus, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d54f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantInfluenceTokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3483, 0x33, 0) GrantInfluenceTokenData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d55e0
bool GrantInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantInfluenceTokenData*>(baseData);
    int estimatedTokenValueAsGold;
    if (analysis.Player) {
        estimatedTokenValueAsGold = analysis.Player->GetInfluence().GetPointsThreshold();
    } else {
        estimatedTokenValueAsGold = 30;
    }
    estimatedTokenValueAsGold = static_cast<int>(
        static_cast<unsigned int>(estimatedTokenValueAsGold) *
        static_cast<unsigned int>(data->m_amount));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{estimatedTokenValueAsGold}, PSEUDOYIELD_INFLUENCE,
            analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d56a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFaithFromHarvest::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FaithData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6990, 0x33, 0) FaithData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d5790
bool GrantFaithFromHarvest::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithData*>(baseData);
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{data->m_amount}, YIELD_FAITH, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5830
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFaithFromFeature::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FaithData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1479, 0x33, 0) FaithData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d5920
bool GrantFaithFromFeature::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const FaithData*>(baseData);
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{data->m_amount}, YIELD_FAITH, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d59c0
GameEffectAnalysis::AnalysisData* GrantRandomTechBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto start = processor.GetDefinitionIndex("StartEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!amount || start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5345, 0x33, 0) BoostData;
    data->m_amount = amount;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

// Linux XP2 RVA 0x20d5b40
bool GrantRandomTechBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const BoostData* const data = static_cast<const BoostData*>(baseData);
    if (!analysis.Player) return true;

    const auto& eraDefinitions = Definitions::GetEraDefinitions();
    const auto* const& startEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_startEra));
    const auto* const& endEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_endEra));
    const Player::Techs& playerTechs = analysis.Player->GetTechs();
    FixedPoint bonus{0};
    int numBoosts = 0;
    if (startEraDef && endEraDef) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEraDef->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEraDef->GetChronologyIndex()) continue;
            for (const auto* const& tech : era->GetTechCollectionReference()) {
                if (!tech) continue;
                if (!Boost::Manager::HasBoost(tech)) continue;
                const TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
                if (playerTechs.HasTech(techType)) continue;
                if (playerTechs.HasBoostBeenTriggered(techType)) continue;
                for (const auto* const& boost : tech->GetBoostCollectionReference()) {
                    if (!boost) continue;
                    bonus += FixedPoint{Boost::Manager::GetBoostValue(boost)};
                    ++numBoosts;
                }
            }
        }
    }

    if (numBoosts > 0) {
        bonus /= FixedPoint{numBoosts};
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bonus, YIELD_SCIENCE, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_CULTURE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5e20
GameEffectAnalysis::AnalysisData* GrantRandomCivicBoostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BoostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto start = processor.GetDefinitionIndex("StartEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const auto end = processor.GetDefinitionIndex("EndEraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    if (!amount || start == UINT32_MAX || end == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7134, 0x33, 0) BoostData;
    data->m_amount = amount;
    data->m_startEra = EraTypes(start);
    data->m_endEra = EraTypes(end);
    return data;
}

// Linux XP2 RVA 0x20d5fa0
bool GrantRandomCivicBoostEffect::Analyze(
    GameModifierAnalysis& analysis,
    const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const BoostData* const data = static_cast<const BoostData*>(baseData);
    if (!analysis.Player) return true;

    const auto& eraDefinitions = Definitions::GetEraDefinitions();
    const auto* const& startEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_startEra));
    const auto* const& endEraDef = eraDefinitions.At(static_cast<uint32_t>(data->m_endEra));
    const Player::Culture& playerCivics = analysis.Player->GetCulture();
    FixedPoint bonus{0};
    int numBoosts = 0;
    if (startEraDef && endEraDef) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEraDef->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEraDef->GetChronologyIndex()) continue;
            for (const auto* const& civic : era->GetCivicCollectionReference()) {
                if (!civic) continue;
                if (!Boost::Manager::HasBoost(civic)) continue;
                const CivicTypes civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
                if (playerCivics.HasCivic(civicType)) continue;
                if (playerCivics.HasBoostBeenTriggered(civicType)) continue;
                for (const auto* const& boost : civic->GetBoostCollectionRef()) {
                    if (!boost) continue;
                    bonus += FixedPoint{Boost::Manager::GetBoostValue(boost)};
                    ++numBoosts;
                }
            }
        }
    }

    if (numBoosts > 0) {
        bonus /= FixedPoint{numBoosts};
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bonus, YIELD_CULTURE, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6280
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantSpyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SpyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7212, 0x33, 0) SpyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d6370
bool GrantSpyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const SpyData*>(baseData);
    if (analysis.Player) {
        analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{data->m_amount}, PSEUDOYIELD_UNIT_SPY,
                analysis.Player, static_cast<PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d6420
GameEffectAnalysis::AnalysisData* GrantUnitEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantUnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 1).AsInt();
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2371, 0x33, 0) GrantUnitData;
    data->m_amount = amount;
    data->m_unit = UnitTypes(type);
    return data;
}

// Linux XP2 RVA 0x20d6560
bool GrantUnitEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantUnitData*>(baseData);
    if (!analysis.City) return true;

    const int cost = analysis.Player->GetUnits().GetCost(data->m_unit);
    const int amount = data->m_amount;
    const UnitTypes unit = data->m_unit;
    const int valuedCost = ValueManager::Value(
        unit, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon,
        *analysis.Player, *analysis.City).AsInt();
    int unitCost = cost;
    if (cost < valuedCost) unitCost = valuedCost;
    const int bonus = static_cast<int>(static_cast<unsigned int>(unitCost) *
                                       static_cast<unsigned int>(amount));
    analysis.ExpectedBonusValue += bonus;
    return true;
}

// Linux XP2 RVA 0x20d6630
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7281, 0x33, 0) GrantYieldData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d6760
bool GrantYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const GrantYieldData*>(baseData);
    if (!data) return false;
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_yield, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20d6800
GameEffectAnalysis::AnalysisData* GrantYieldFromYieldRateEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Multiplier", 0).AsInt();
    const auto granted = processor.GetDefinitionIndex("YieldToGrant", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto based = processor.GetDefinitionIndex("YieldToBaseOn", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || granted == UINT32_MAX || based == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7312, 0x33, 0) GrantYieldData;
    data->m_multiplier = amount;
    data->m_yieldGranted = YieldTypes(granted);
    data->m_yieldBased = YieldTypes(based);
    return data;
}

// Linux XP2 RVA 0x20d6980
bool GrantYieldFromYieldRateEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (analysis.Player) {
        const auto* data = static_cast<const GrantYieldData*>(baseData);
        FixedPoint expectedAmount = analysis.Player->GetYieldRate(data->m_yieldBased) * data->m_multiplier;
        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(expectedAmount, data->m_yieldGranted, analysis.Player),
            analysis.DiscountRate, analysis.StartTurn).AsInt());
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6a60
GameEffectAnalysis::AnalysisData* AdjustPurchasePlotEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    PurchasePlotData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6694, 0x33, 0) PurchasePlotData;
        data->m_multiplier = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d6b50
bool AdjustPurchasePlotEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    analysis.Yield = GameCore::YIELD_GOLD;
    if (analysis.City) {
        if (analysis.City->GetCityBuildAI().GetBestPlotToBuy().IsValid()) {
            const int baseCost = analysis.City->GetGold().GetPlotPurchaseCost(
                analysis.City->GetCityBuildAI().GetBestPlotToBuy(), false);
            const auto earning = analysis.Player->GetTreasury().GetGoldYield();
            if (earning.AsInt() > 0) {
                const int turnsToEarnPlot = baseCost / earning.AsInt();
                const float discount = std::pow(
                    1.0f + analysis.DiscountRate, static_cast<float>(turnsToEarnPlot));
                if (discount != 0.0f) {
                    analysis.ExpectedBonusValue +=
                        static_cast<int>(static_cast<float>(baseCost) / discount);
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x20d6c60
GameEffectAnalysis::AnalysisData* AdjustResourceAccumulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PlayerResourceAccumulationtData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7989, 0x33, 0) PlayerResourceAccumulationtData;
    data->m_amount = amount;
    data->eResource = ResourceTypes(resource);
    return data;
}

// Linux XP2 RVA 0x20d6d90
bool AdjustResourceAccumulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerResourceAccumulationtData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const auto& playerResources = analysis.Player->GetResources();
    if (data->eResource != static_cast<ResourceTypes>(-1)) {
        const int iBonus = playerResources.GetResourceAmount(
            data->eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, data->eResource, iBonus, FixedPoint(analysis.DiscountRate),
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    } else {
        for (auto* const pkResourceInfo : Definitions::GetResourceDefinitions()) {
            if (!pkResourceInfo) continue;

            const auto* pkResourceConsumptionInfo =
                Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (!pkResourceConsumptionInfo || !pkResourceConsumptionInfo->IsAccumulate()) continue;

            const int iBonus = playerResources.GetResourceAmount(
                static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()),
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) * data->m_amount;
            analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
                *analysis.Player, static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()),
                iBonus, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern GameCore::PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6f70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustScienceVictoryPointsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ScienceVictoryData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7455, 0x33, 0) ScienceVictoryData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d7060
bool AdjustScienceVictoryPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    int numPlayersInSpaceRace = 0;
    int numPlayersAheadOfMe = 0;
    const GameCore::FixedPoint myScore = analysis.Player->GetStats().GetScienceVictoryPoints();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    for (GameCore::Player::Instance* const major : aliveMajors) {
        const GameCore::FixedPoint scienceScore = major->GetStats().GetScienceVictoryPoints();
        if (scienceScore > GameCore::FixedPoint{0}) ++numPlayersInSpaceRace;
        if (scienceScore > myScore) ++numPlayersAheadOfMe;
    }

    const int baseValue = numPlayersAheadOfMe * numPlayersAheadOfMe + numPlayersInSpaceRace;
    analysis.ExpectedBonusValue += ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{baseValue}, GameCore::PSEUDOYIELD_SPACE_RACE,
        analysis.Player, static_cast<GameCore::PlayerTypes>(-1)).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d73a0
GameEffectAnalysis::AnalysisData* TerrainAdjacencyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TerrainData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto terrain = processor.GetDefinitionIndex("TerrainType", Definitions::GetTerrainDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX || terrain == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7536, 0x33, 0) TerrainData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_terrain = TerrainTypes(int(terrain));
    data->m_district = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d7560
bool TerrainAdjacencyEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TerrainData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;

    const auto* district = analysis.City->GetDistricts().GetDistrict(data->m_district, false);
    if (district) {
        const HEXVec_i location(district->GetLocation().x, district->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numNeighbors = 0;
        // Linux XP2 RVA 0x20dcaf0
        auto checkTerrainFcn = [&map, &numNeighbors, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetTerrainType() == data->m_terrain) ++numNeighbors;
        };
        Hex::EnumerateNeighborhood(location, 1, checkTerrainFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numNeighbors * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    } else {
        const HEXVec_i location(analysis.City->GetLocation().x, analysis.City->GetLocation().y);
        const auto& map = Context::Globals::GetMap();
        int numTiles = 0;
        // Linux XP2 RVA 0x20dcb60
        auto checkTerrainFcn = [&map, &numTiles, data](const HEXVec_i& point) {
            const auto* mapInstance = map;
            const PlotCoord plotLocation(
                Map::Hexspace::XToPlotX(point.i, point.j), point.j);
            const auto* plot = mapInstance->GetPlot(plotLocation);
            if (plot && plot->GetTerrainType() == data->m_terrain) ++numTiles;
        };
        Hex::EnumerateNeighborhood(location, 3, checkTerrainFcn);

        const FixedPoint bonus = ValueManager::NormalizeYields(
            FixedPoint{numTiles * data->m_amount}, data->m_yield, analysis.Player);
        analysis.ExpectedBonusValue += (
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                bonus, FixedPoint{analysis.DiscountRate}, analysis.StartTurn)).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d7a40
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7598, 0x33, 0) YieldChangeData;
    data->m_multiplier = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d7b70
bool AdjustPlayerYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_yield) {
        const auto stream = ValueManager::NormalizeYields(FixedPoint{data->m_multiplier}, data->m_yield, nullptr);
        const auto value =
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20d7f70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerTributaryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7675, 0x33, 0) YieldChangeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d80a0
bool AdjustPlayerYieldPerTributaryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;
    const int count = analysis.Player->GetInfluence().CountTributaries();
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, analysis.Player);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20d81d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTradeYieldPerDestLuxuryInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTradeYieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7989, 0x33, 0) CityTradeYieldChangeData;
    data->m_Amount = amount;
    data->m_YieldType = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d8300
bool AdjustCityTradeYieldPerDestLuxuryInternational::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges & changes) const {
    if (!baseData) return false;

    const auto * data = static_cast<const CityTradeYieldChangeData *>(baseData);
    if (analysis.City &&
        (analysis.Yield == static_cast<YieldTypes>(-1) ||
         analysis.Yield == data->m_YieldType)) {
        GameCore::City::Trade CityTrade = analysis.City->GetTrade();
        CityTrade.IterateOutgoingRoutes(std::function<void(const GameCore::Trade::Route&)>(
            // Linux XP2 RVA 0x20dcca0
            [&data, &analysis](const GameCore::Trade::Route& route) {
                const GameCore::Player::CityID cityID = route.GetDestinationCity();
                const GameCore::City::Instance* DestCity = GameCore::City::CManager::GetCity(cityID);
                const int numLuxuries = DestCity->GetResources().CountLocalResources(
                    GameCore::ResourceClassTypes::RESOURCECLASS_LUXURY);
                const GameCore::FixedPoint value = GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{numLuxuries * data->m_Amount}, data->m_YieldType, analysis.Player);
                analysis.ExpectedBonusValue += GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                    value, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
            }));
    }
    return true;
}

// Linux XP2 RVA 0x20d83d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityTradeYieldPerDestStrategicInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityTradeYieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7757, 0x33, 0) CityTradeYieldChangeData;
    data->m_Amount = amount;
    data->m_YieldType = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d8500
bool AdjustCityTradeYieldPerDestStrategicInternational::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const CityTradeYieldChangeData*>(baseData);
    if (analysis.City &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_YieldType)) {
        GameCore::City::Trade CityTrade = analysis.City->GetTrade();
        CityTrade.IterateOutgoingRoutes(std::function<void(const GameCore::Trade::Route&)>(
            // Linux XP2 RVA 0x20dce50
            [&data, &analysis](const GameCore::Trade::Route& route) {
                const GameCore::Player::CityID cityID = route.GetDestinationCity();
                const GameCore::City::Instance* DestCity = GameCore::City::CManager::GetCity(cityID);
                const int numResources = DestCity->GetResources().CountLocalResources(
                    GameCore::ResourceClassTypes::RESOURCECLASS_STRATEGIC);
                const GameCore::FixedPoint value = GameCore::AI::ValueManager::NormalizeYields(
                    GameCore::FixedPoint{numResources * data->m_Amount}, data->m_YieldType, analysis.Player);
                analysis.ExpectedBonusValue += GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                    value, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
            }));
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d85d0
GameEffectAnalysis::AnalysisData* AdjustDistrictProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    DistrictProductionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7801, 0x33, 0) DistrictProductionData;
    data->ProductionModifier = amount;
    data->DistrictType = DistrictTypes(int(district));
    return data;
}

// Linux XP2 RVA 0x20d8700
bool AdjustDistrictProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData,
                                             AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const DistrictProductionData*>(baseData);
    if (!analysis.City) return true;
    if (data->DistrictType == DistrictTypes::NO_DISTRICT) return true;
    const auto* district = analysis.City->GetDistricts().GetDistrict(data->DistrictType, true);
    if (!district) return true;
    const int product = district->GetYield(YIELD_PRODUCTION) * data->ProductionModifier;
    const FixedPoint income = ValueManager::NormalizeYields(
        FixedPoint{float(product) * 0.01f}, YIELD_PRODUCTION, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8810
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateFirstInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7839, 0x33, 0) TokenData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d8900
bool AdjustDuplicateFirstInfluenceTokenEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TokenData*>(baseData);
    if (!analysis.Player) return true;
    if (!analysis.Player->GetInfluence().CanGiveInfluence()) return true;

    int estimatedTokenValueAsGold;
    if (analysis.Player) {
        const int threshold = analysis.Player->GetInfluence().GetPointsThreshold();
        const int minorCount = Context::Globals::GetGame()->GetPlayerManager().GetAliveMinorsCount();
        estimatedTokenValueAsGold = static_cast<int>(static_cast<unsigned int>(threshold) *
                                                     static_cast<unsigned int>(minorCount));
    } else {
        estimatedTokenValueAsGold = 30;
    }

    estimatedTokenValueAsGold = static_cast<int>(
        static_cast<unsigned int>(estimatedTokenValueAsGold) *
        static_cast<unsigned int>(data->m_Amount));
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(FixedPoint{estimatedTokenValueAsGold},
                                            PSEUDOYIELD_INFLUENCE, analysis.Player,
                                            static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8a10
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateInfluenceTokenRivalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TokenData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7878, 0x33, 0) TokenData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d8b00
bool AdjustDuplicateInfluenceTokenRivalEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const TokenData*>(baseData);
    if (!analysis.Player) return true;
    if (!analysis.Player->GetInfluence().CanGiveInfluence()) return true;

    int pointsThreshold = 30;
    if (analysis.Player) pointsThreshold = analysis.Player->GetInfluence().GetPointsThreshold();

    for (GameCore::Player::Instance* MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() == static_cast<GameCore::PlayerTypes>(-1)) continue;

        const GameCore::Player::Instance& suz = GameCore::Context::Globals::GetPlayer(
            MinorCiv->GetInfluence().GetSuzerain());
        if (analysis.Player->GetCulture().GetCurrentGovernment() ==
            suz.GetCulture().GetCurrentGovernment()) continue;

        const int estimatedTokenValueAsGold = data->m_Amount * pointsThreshold;
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                GameCore::FixedPoint{estimatedTokenValueAsGold}, GameCore::PSEUDOYIELD_INFLUENCE,
                analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d8cc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustFullAccessStrategicEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FullAccessData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool access = processor.GetBooleanValue("Access", true);
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7925, 0x33, 0) FullAccessData;
    data->m_Access = access;
    return data;
}

// Linux XP2 RVA 0x20d8d80
bool AdjustFullAccessStrategicEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const FullAccessData*>(baseData);
    if (!data) return false;

    if (analysis.Player) {
        for (const auto& resource : Definitions::GetResourceDefinitions()) {
            if (resource->GetResourceClassTypeHash() !=
                Utilities::MakeHash("RESOURCECLASS_STRATEGIC"))
                continue;

            const int eachValue = ValueManager::GainResourceValue(
                *analysis.Player,
                static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                data->m_Access * 2 - 1, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn, analysis.TimeHorizon).AsInt();
            analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                FixedPoint{eachValue}, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8f90
GameEffectAnalysis::AnalysisData* AdjustSpyBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    SpyBonusData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool offense = processor.GetBooleanValue("Offense", true);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7989, 0x33, 0) SpyBonusData;
        data->m_Offense = offense;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d90c0
bool AdjustSpyBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const SpyBonusData*>(baseData);
    if (!data) return false;
    if (analysis.Player) {
        const auto* spyID = Definitions::GetUnitDefinitions().Find(
            Utilities::MakeHash("UNIT_SPY"));
        if (!spyID) return false;

        const int numSpies = analysis.Player->GetUnits().GetNumUnitsOfType(
            static_cast<UnitTypes>(spyID->GetCollectionIndex()));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                FixedPoint{float(numSpies * data->m_Amount) * 0.05f},
                GameCore::PSEUDOYIELD_UNIT_SPY, analysis.Player,
                static_cast<GameCore::PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d91d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNumberStolenTechsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    SpyBonusData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8031, 0x33, 0) SpyBonusData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d92c0
bool AdjustNumberStolenTechsEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const SpyBonusData*>(baseData);
    if (!analysis.Player) return true;

    for (auto unit = analysis.Player->GetUnits().Begin();
         unit != analysis.Player->GetUnits().End(); unit++) {
        const auto& kUnit = *unit;
        const auto& operationQueue = kUnit.GetOperationQueue();
        for (auto Oper = operationQueue.Begin(); Oper != operationQueue.End(); ++Oper) {
            if (GameCore::Types::GetHash(Oper->eOperation) != 0xd8687469) continue;

            analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
                ValueManager::NormalizePseudoYields(
                    GameCore::FixedPoint{data->m_Amount}, GameCore::PSEUDOYIELD_UNIT_SPY,
                    analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
                GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6072, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d9760
bool AdjustTradeRouteTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance* majorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        if (!GameCore::Trade::Manager::Get().HasAnyRoute(
                analysis.Player->GetID(), majorCiv->GetID())) continue;

        const FixedPoint tourismAmount = analysis.Player->GetCulture().ComputeTourismOn(majorCiv->GetID());
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                tourismAmount * FixedPoint{data->m_amount} * FixedPoint{0.01f},
                GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d9920
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteDestinationAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8148, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d9a50
bool AdjustTradeRouteDestinationAllyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const TradeData*>(baseData);
    if (analysis.Player &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_Yield)) {
        const auto& tradeManager = GameCore::Trade::Manager::Get();
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            tradeManager.IterateIncomingRoutes(city.GetComponentID(),
                // Linux XP2 RVA 0x20dd000
                [&analysis, &data](const GameCore::Trade::Route& route) {
                    const auto* originCity = GameCore::City::CManager::GetCity(route.GetOriginCity());
                    const auto originOwner = originCity->GetOwner();
                    if (originOwner == analysis.Player->GetID()) return;
                    if (!analysis.Player->GetDiplomacy().HasAllied(originOwner)) return;
                    const auto value = ValueManager::DiscountTimedIncomeStream(
                        ValueManager::NormalizeYields(
                            FixedPoint{data->m_amount}, data->m_Yield, analysis.Player),
                        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
                    analysis.ExpectedBonusValue += value.AsInt();
                });
        }
    }
    return true;
}

// Linux XP2 RVA 0x20d9b90
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteOriginAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8148, 0x33, 0) TradeData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d9cc0
bool AdjustTradeRouteOriginAllyEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    if (!baseData) return false;
    const auto * data = static_cast<const TradeData *>(baseData);
    if (analysis.Player &&
        (analysis.Yield == static_cast<YieldTypes>(-1) || analysis.Yield == data->m_Yield)) {
        const auto & tradeManager = GameCore::Trade::Manager::Get();
        for (const GameCore::City::Instance & city : analysis.Player->GetCities()) {
            tradeManager.IterateOutgoingRoutes(city.GetComponentID(),
                // Linux XP2 RVA 0x20dd1d0
                [&analysis, &data](const GameCore::Trade::Route & route) {
                    const auto * destinationCity =
                        GameCore::City::CManager::GetCity(route.GetDestinationCity());
                    const auto owner = destinationCity->GetOwner();
                    if (owner == analysis.Player->GetID()) return;
                    if (!analysis.Player->GetDiplomacy().HasAllied(owner)) return;
                    const auto value = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
                        GameCore::AI::ValueManager::NormalizeYields(
                            GameCore::FixedPoint{data->m_amount}, data->m_Yield, analysis.Player),
                        GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
                    analysis.ExpectedBonusValue += value.AsInt();
                });
        }
    }
    return true;
}

// Linux XP2 RVA 0x20d9e00
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerToken::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PlayerYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2075, 0x33, 0) PlayerYieldData;
    data->m_amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20d9f30
bool AdjustPlayerYieldPerToken::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_Yield) return true;

    const int amount = analysis.Player->GetInfluence().CountTokensGivenToAnyPlayer() * data->m_amount;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(FixedPoint{amount}, data->m_Yield, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20da000
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerTributaryModEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8277, 0x33, 0) YieldChangeData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20da170
bool AdjustPlayerYieldPerTributaryModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;

    const auto currentIncome = analysis.Player->GetStats().GetYield(data->m_yield, true);
    const int numTributaries = analysis.Player->GetInfluence().CountTributaries();
    const auto value = ValueManager::NormalizeYields(
        data->m_multiplier * currentIncome * FixedPoint{numTributaries}, data->m_yield, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20da2a0
GameEffectAnalysis::AnalysisData* AdjustPlayerDistrictPilliageModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PillageModData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8315, 0x33, 0) PillageModData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20da390
bool AdjustPlayerDistrictPilliageModEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    int plunderValue = 0;
    const auto& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    for (const auto& knownCity : playerKnowledge.GetKnownCities()) {
        if (analysis.Player->GetDiplomacy().IsAtWarWith(knownCity.GetOwner())) {
            const GameCore::City::Instance* const enemyCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            if (enemyCity) {
                for (const unsigned int& districtID : enemyCity->GetDistricts()) {
                    const GameCore::District::Instance* enemyDistrict =
                        enemyCity->GetDistricts().GetDistrictByID(districtID);
                    plunderValue += GameCore::Definitions::GetDistrictDefinitions()
                        .At(static_cast<unsigned int>(enemyDistrict->GetType()))->GetPlunderAmount();
                }
            }
        }
    }

    FixedPoint expectedValue{float(plunderValue) * 0.2f * data->m_Amount * 0.01f};
    expectedValue = ValueManager::NormalizeYields(expectedValue, GameCore::YIELD_GOLD, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20da5d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitNoForeignSpreadEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ForeignSpreadData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("NoSpread", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3398, 0x33, 0) ForeignSpreadData;
    data->m_noSpread = value;
    return data;
}

// Linux XP2 RVA 0x20da6a0
bool AdjustUnitNoForeignSpreadEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const int numCities = analysis.Player->GetCities().GetCount();
    int numNoSpreadUnits = 0;
    for (const auto& unit : analysis.Player->GetUnits()) {
        if (unit.GetReligion().IsNoForeignSpread()) ++numNoSpreadUnits;
    }

    const FixedPoint baseValue = ValueManager::NormalizePseudoYields(
        FixedPoint{3}, GameCore::PSEUDOYIELD_UNIT_RELIGIOUS, analysis.Player,
        static_cast<PlayerTypes>(-1));
    const FixedPoint expectedValue =
        baseValue * FixedPoint{numNoSpreadUnits} / FixedPoint{numCities};
    analysis.ExpectedBonusValue -= ValueManager::DiscountTimedIncomeStream(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20da850
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerTradeRouteDomesticEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8195, 0x33, 0) TradeData;
    data->m_Amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20da980
bool AdjustPlayerTradeRouteDomesticEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const int amount = int(unsigned(analysis.Player->GetTrade().GetOutgoingRouteCapacity()) * unsigned(data->m_Amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_Yield, analysis.Player);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20daaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerTradeRouteForeignEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8455, 0x33, 0) TradeData;
    data->m_Amount = amount;
    data->m_Yield = static_cast<YieldTypes>(yield);
    return data;
}

// Linux XP2 RVA 0x20dabd0
bool AdjustPlayerTradeRouteForeignEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const int amount = int(unsigned(analysis.Player->GetTrade().GetOutgoingRouteCapacity()) * unsigned(data->m_Amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_Yield, analysis.Player);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20dacf0
GameEffectAnalysis::AnalysisData* AdjustPillageImprovementModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PillageModData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8491, 0x33, 0) PillageModData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dade0
bool AdjustPillageImprovementModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;

    if (!analysis.Player) return true;

    const auto& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    int plunderValue = 0;
    for (const CityKnowledge& knownCity : playerKnowledge.GetKnownCities()) {
        if (!analysis.Player->GetDiplomacy().IsAtWarWith(knownCity.GetOwner())) continue;

        const auto* enemyCity = City::CManager::GetCity(knownCity.GetId());
        if (!enemyCity) continue;

        const auto& enemyPlayer = Player::Manager::GetInstance().GetPlayer(enemyCity->GetOwner());
        const auto& improvementPlots = enemyPlayer.GetImprovements().GetImprovementPlots();
        for (const int plotID : improvementPlots) {
            const auto* plot = Context::Globals::GetMap()->GetPlot(plotID);
            if (plot) {
                const auto improvement = plot->GetImprovementType();
                (void)improvement;
                plunderValue += Definitions::GetImprovementDefinitions()
                    .At(static_cast<unsigned int>(plot->GetImprovementType()))->GetPlunderAmount();
            }
        }
    }

    FixedPoint expectedValue{
        static_cast<float>(plunderValue) * 0.2f * data->m_Amount * 0.01f};
    expectedValue = ValueManager::NormalizeYields(expectedValue, YIELD_GOLD, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db050
GameEffectAnalysis::AnalysisData* AdjustUnitSpyOperationTimeEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    OperationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto operation = processor.GetDefinitionIndex("OperationType",
        Definitions::GetUnitOperationDefinitions(), UINT32_MAX);
    if (!amount || operation == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8555, 0x33, 0) OperationData;
    data->m_Amount = amount;
    data->opType = UnitOperationTypes(operation);
    return data;
}

// Linux XP2 RVA 0x20db180
bool AdjustUnitSpyOperationTimeEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const OperationData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && data->opType != static_cast<GameCore::UnitOperationTypes>(-1)) {
        const bool isOperation = analysis.Unit->GetEspionage().GetOperation() == data->opType;
        const FixedPoint expectedValue = ValueManager::NormalizePseudoYields(
            FixedPoint{float(data->m_Amount) * (isOperation ? 1.0f : 0.5f) * 0.01f},
            GameCore::PSEUDOYIELD_UNIT_SPY,
            &GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Unit->GetOwner()),
            static_cast<GameCore::PlayerTypes>(-1));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db2a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitStrengthReductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    StengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6313, 0x33, 0) StengthData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20db390
bool AdjustUnitStrengthReductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const StengthData*>(baseData);
    if (analysis.Unit) {
        const float multiplier =
            static_cast<float>(analysis.Unit->GetCombat(false)) /
            static_cast<float>(Player::Manager::GetInstance()
                                   .GetPlayer(analysis.Unit->GetOwner())
                                   .GetStats()
                                   .GetMaxMeleeStrengthTrained()) * 0.5f;
        const FixedPoint expectedValue = ValueManager::NormalizePseudoYields(
            FixedPoint{static_cast<float>(data->m_Amount) * multiplier * 0.01f},
            GameCore::PSEUDOYIELD_UNIT_COMBAT,
            &Player::Manager::GetInstance().GetPlayer(analysis.Unit->GetOwner()),
            static_cast<PlayerTypes>(-1));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db4e0
GameEffectAnalysis::AnalysisData* AdjustCityEraTagUnitProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto promotion = processor.GetDefinitionIndex("UnitPromotionClass",
        Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX);
    const auto era = processor.GetDefinitionIndex("EraType", Definitions::GetEraDefinitions(), UINT32_MAX);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (era == UINT32_MAX || !amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8631, 0x33, 0) EraTagData;
    data->m_Amount = amount;
    data->m_ClassTag = UnitPromotionClassTypes(promotion);
    data->m_EraType = EraTypes(era);
    return data;
}

// Linux XP2 RVA 0x20db650
bool AdjustCityEraTagUnitProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const EraTagData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (data->m_EraType == EraTypes(-1)) return true;

    auto* const owningPlayer = &Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
    if (owningPlayer->GetEra() != data->m_EraType) return false;

    const auto* unitDef = Definitions::GetUnitDefinitions().Find(static_cast<unsigned int>(
        owningPlayer->GetStats().GetBestUnitOfPromotionClass(data->m_ClassTag)));
    if (!unitDef) return false;

    const EraTypes unitEra = Unit::Manager::Get().GetEra(unitDef);
    if (Definitions::GetEraDefinitions().At(static_cast<unsigned int>(unitEra))->GetChronologyIndex() <
        Definitions::GetEraDefinitions().At(static_cast<unsigned int>(data->m_EraType))->GetChronologyIndex()) return false;

    FixedPoint multiplier =
        FixedPoint{unitDef->GetCombat()} /
        FixedPoint{std::max(owningPlayer->GetStats().GetMaxMeleeStrengthTrained(), 1)};
    FixedPoint unitsperturn =
        analysis.City->GetCityBuildAI().GetCityYield(YIELD_PRODUCTION) /
        FixedPoint{(unitDef->GetCost() < 1 ? 1 : unitDef->GetCost())};
    FixedPoint perTurnValue = ValueManager::NormalizePseudoYields(
        (multiplier * unitsperturn).ScaleByPercentage(FixedPoint{data->m_Amount}, nullptr),
        PSEUDOYIELD_UNIT_COMBAT,
        &Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner()), PlayerTypes(-1));
    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        perTurnValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

// Linux XP2 RVA 0x20db8c0
GameEffectAnalysis::AnalysisData* AdjustPlayerWarWearinessModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    WarWearinessData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool domestic = processor.GetBooleanValue("Domestic", false);
    const bool enemy = processor.GetBooleanValue("Enemy", false);
    const bool overall = processor.GetBooleanValue("Overall", false);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const bool applies = overall || enemy || domestic;
    if (!applies || !amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5962, 0x33, 0) WarWearinessData;
    data->m_Amount = amount;
    data->m_Halved = !overall && (enemy != domestic);
    return data;
}

// Linux XP2 RVA 0x20dba60
bool AdjustPlayerWarWearinessModEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const WarWearinessData*>(baseData);
    if (!analysis.Player) return true;

    for (const auto& thiscity : analysis.Player->GetCities()) {
        const int weariness =
            analysis.Player->GetDiplomacy().GetCityWarWeariness(&thiscity);
        float amenitiesSaved = static_cast<float>(weariness) *
            (1.0f + static_cast<float>(data->m_Amount) * -0.01f);
        if (data->m_Halved) amenitiesSaved *= 0.5f;

        analysis.ExpectedBonusValue += ValueManager::AmenityValue(
            *analysis.Player, thiscity, static_cast<int>(amenitiesSaved),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_INFLUENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbbc0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceEnvoysData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8738, 0x33, 0) AllianceEnvoysData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dbcb0
bool AdjustAllianceEnvoysEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceEnvoysData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const int numTributaries =
        Player::Manager::GetInstance().GetPlayer(analysis.Opponent).GetInfluence().CountTributaries();
    const auto value = ValueManager::NormalizePseudoYields(
        FixedPoint{numTributaries * data->m_Amount}, PSEUDOYIELD_INFLUENCE,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto discounted = ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    return discounted.AsInt() != 0;
}

// Linux XP2 RVA 0x20dbdb0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAlliancePlayerStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceStrengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8773, 0x33, 0) AllianceStrengthData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dbea0
bool AdjustAlliancePlayerStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const AllianceStrengthData*>(baseData);
    if (!analysis.Unit) return true;
    if (analysis.Unit1 == UnitTypes::NO_UNIT) return true;
    if (analysis.Count <= 0) return true;

    const auto& opposingUnit = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (opposingUnit->GetCombat() <= 0) return true;

    const float strength = analysis.Unit->GetCombat(false) +
        Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
        opposingUnit->GetCombat();
    analysis.ExpectedBonusValue += static_cast<int>((0.0f > strength ? 0.0f :
        analysis.Unit->GetCombat(false) +
            Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
            opposingUnit->GetCombat()) * static_cast<float>(analysis.Count));
    return true;
}

// Linux XP2 RVA 0x20dbfe0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceResearchAgreementEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceResearchData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8812, 0x33, 0) AllianceResearchData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc0d0
bool AdjustAllianceResearchAgreementEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceResearchData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const TechTypes stolenTech =
        analysis.Player->GetTechs().FindBestTechtoStealFromPlayer(analysis.Opponent);
    if (stolenTech != static_cast<TechTypes>(-1)) {
        const FixedPoint fullTechValue = ValueManager::Value(
            stolenTech, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn + data->m_Amount, analysis.TimeHorizon,
            *analysis.Player, nullptr);
        analysis.ExpectedBonusValue +=
            (fullTechValue * FixedPoint{0.5f}).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceScienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceScienceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8850, 0x33, 0) AllianceScienceData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc2b0
bool AdjustAllianceScienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceScienceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const auto income = ValueManager::NormalizeYields(
        FixedPoint{data->m_Amount}, YIELD_SCIENCE, analysis.Player) * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountTimedIncomeStream(income,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc3a0
GameEffectAnalysis::AnalysisData* AdjustAllianceTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceTourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8885, 0x33, 0) AllianceTourismData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc4d0
bool AdjustAllianceTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceTourismData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const FixedPoint partnerTourism = Player::Manager::GetInstance()
        .GetPlayer(analysis.Opponent).GetStats().GetTourism();
    const auto income = ValueManager::NormalizePseudoYields(
        partnerTourism * data->m_Amount, GameCore::PSEUDOYIELD_TOURISM,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto bonusValue = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += bonusValue.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc5e0
GameEffectAnalysis::AnalysisData* AdjustAllianceYieldFromReligionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AllianceYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount != 0.0f) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8920, 0x33, 0) AllianceYieldData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc710
bool AdjustAllianceYieldFromReligionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const auto* partnerReligion =
        Player::Manager::GetInstance().GetPlayer(analysis.Opponent).GetReligion().GetReligionCreated();
    if (partnerReligion) {
        FixedPoint bonusValue{0};
        for (const auto& city : analysis.Player->GetCities()) {
            bonusValue += ValueManager::NormalizeYields(
                data->m_Amount * FixedPoint{city.GetReligion().GetNumFollowers(partnerReligion->m_eReligion)},
                YIELD_FAITH, analysis.Player);
        }

        const auto value = ValueManager::DiscountTimedIncomeStream(
            bonusValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
        return true;
    }
    return true;
}

extern AiTargetType TARGET_RELIGIOUS_UNIT;

// Linux XP2 RVA 0x20cd3a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitCannotAttackEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cd3b0
bool AdjustUnitCannotAttackEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Unit && analysis.Unit1 == static_cast<GameCore::UnitTypes>(-1) || !analysis.Player) return false;

    const GameCore::ReligionTypes myReligion =
        analysis.Player->GetReligiousAI().GetFavoredReligion();
    if (myReligion == static_cast<GameCore::ReligionTypes>(-1)) return true;

    const auto& cities = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities();
    unsigned numUnconvertedCities = 0;
    for (const GameCore::AI::CityKnowledge& cityKnowledge : cities) {
        if (cityKnowledge.TimeSinceSeen() <= 2 &&
            cityKnowledge.GetReligion() != myReligion) {
            ++numUnconvertedCities;
        }
    }

    const GameCore::AI::TargetList targets =
        analysis.Player->GetTargets().GetTargetList().Filter(
            // Linux XP2 RVA 0x20dc8d0
            [](const GameCore::AI::AiTarget& target) {
                return target.TargetType == TARGET_RELIGIOUS_UNIT;
            });
    if (targets.size() >= (numUnconvertedCities >> 1)) {
        const GameCore::FixedPoint valueReduction{
            float(targets.size()) / float(numUnconvertedCities)};
        analysis.ExpectedBonusValue -= ValueManager::DiscountTimedIncomeStream(
            valueReduction, GameCore::FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20c5450
GameEffectAnalysis::AnalysisData* AdjustDistrictPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2702, 0x33, 0) DistrictPropertyData;
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data;
}

// Linux XP2 RVA 0x20c5760
bool AdjustDistrictPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20c9970
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoCapResourceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9980
bool AdjustNoCapResourceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (analysis.Player && analysis.Player->GetID() == analysis.Opponent &&
        analysis.Resource != ResourceTypes::NO_RESOURCE) {
        const int numResources = analysis.Player->GetResources().GetResourceAmount(
            analysis.Resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        if (numResources > 1) {
            FixedPoint income(0);
            for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
                const FixedPoint cityIncome = ValueManager::AmenityValue(
                    *analysis.Player, city, 1, FixedPoint{analysis.DiscountRate},
                    analysis.StartTurn, analysis.TimeHorizon);
                income = income < cityIncome ? cityIncome : income;
            }
            analysis.ExpectedBonusValue += income.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9cf0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9d00
bool AdjustNoGreatPersonPtsEffect::Analyze(GameModifierAnalysis & analysis,
                                           const GameEffectAnalysis::AnalysisData *,
                                           AiMapChanges &) const {
    const GameCore::GreatPersonClassTypes gpClass = analysis.GreatPersonClass;
    FixedPoint income{0};
    if (analysis.Player->GetID() == analysis.Opponent) {
        for (GameCore::Player::Instance * const & major :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major == analysis.Player) {
                income -= major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass) *
                    FixedPoint{2};
            } else if (!analysis.Player->GetDiplomacy().HasAllied(major->GetID())) {
                income += major->GetGreatPeoplePoints().GetPointsEarnedThisTurn(gpClass);
            }
        }

        const FixedPoint netIncome =
            ValueManager::NormalizeYields(income, GameCore::YIELD_GOLD, analysis.Player);
        analysis.ExpectedBonusValue +=
            ValueManager::DiscountTimedIncomeStream(
                netIncome, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
                analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d8ef0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustOpenBordersInfluenceEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d8f00
bool AdjustOpenBordersInfluenceEffect::Analyze(
    GameModifierAnalysis & analysis, const AnalysisData *, AiMapChanges &) const {
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance * MinorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors()) {
        if (MinorCiv->GetInfluence().GetSuzerain() != analysis.Player->GetID()) {
            analysis.ExpectedBonusValue += 10;
        }
    }
    return true;
}

// Linux XP2 RVA 0x20cc6f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteImmunityEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20cc700
bool AdjustTradeRouteImmunityEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData *, AiMapChanges &) const {
    if (analysis.Player && analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1) &&
        analysis.Player->GetTrade().GetOutgoingRouteCapacity() >
            analysis.Player->GetUnits().GetNumUnitsOfType(analysis.Unit1)) {
        analysis.ExpectedBonusValue += unsigned((ValueManager::TradeRouteValue(
            analysis.Player, GameCore::FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon, 1) * GameCore::FixedPoint{0.01f}).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20d1b90
GameCore::AI::GameEffectAnalysis::AnalysisData * ExploreMapEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d1ba0
bool ExploreMapEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (analysis.Player) {
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            FixedPoint{analysis.Player->GetTargets().NumUnrevealedTiles()},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            FixedPoint{analysis.Player->GetTargets().NumNotVisibleTiles() * 0.5f},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d2350
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorCopyLuxuriesEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d2360
bool GovernorCopyLuxuriesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const auto& playerResources = cityPlayer.GetResources();
    for (auto* const& resource : GameCore::Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceTypeHash() != 0xa9f06a65u) continue;
        if (playerResources.GetResourceAmount(
                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()),
                GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 0)
            continue;

        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player,
            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), 1,
            FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d71a0
GameCore::AI::GameEffectAnalysis::AnalysisData * MountainTunnelEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d71b0
bool MountainTunnelEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return true;

    int numAdjacentRoads = 0;
    const auto& map = Context::Globals::GetMap();
    const auto& routeManager = Map::Route::Manager::Get(*map);
    bool hasNeighborPortal = false;
    bool hasNeighborMountain = false;
    // Linux XP2 RVA 0x20dca90
    const auto adjacentRoads = [&](const Map::Plot::Instance* plot) {
        if (plot->IsRoute()) {
            ++numAdjacentRoads;
        } else if (routeManager.GetPortalAtPlot(plot)) {
            hasNeighborPortal = true;
        }
        if (plot->IsMountain()) hasNeighborMountain = true;
    };
    map->IterateRing(analysis.Plot, 1, adjacentRoads);

    if (!hasNeighborPortal && hasNeighborMountain) {
        const FixedPoint tradeValuePerTurn =
            ValueManager::GetBestTradeRouteValue(analysis.Player) *
            FixedPoint{numAdjacentRoads} * FixedPoint{0.5f};
        const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
            tradeValuePerTurn, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
            analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

// Linux XP2 RVA 0x20d16c0
GameCore::AI::GameEffectAnalysis::AnalysisData * RecommissionReactorEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d16d0
bool RecommissionReactorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;

    const FixedPoint reactorFailureChance =
        Game::Fallout::Manager::Get().GetChanceOfNuclearAccident(analysis.City, 1);
    const FixedPoint chancePerTurn = reactorFailureChance * FixedPoint{0.01f};
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* cityKnowledge = knowledge.GetKnownCity(analysis.City->GetComponentID());
    if (!cityKnowledge) return true;

    const FixedPoint cityValue = ValueManager::CityValue(*cityKnowledge, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        chancePerTurn * cityValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

// Linux XP2 RVA 0x20c53a0
bool AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(FixedPoint{float(data->m_amount) * 0.5f},
            data->m_gppYieldType, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20d16a0
bool GrantHeroEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    analysis.ExpectedBonusValue += 1000;
    return true;
}

// Linux XP2 RVA 0x20d3740
bool AdjustGreatPersonPatronageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const PatronageData* const data = static_cast<const PatronageData*>(baseData);
    YieldTypes yieldType = data->yieldType;
    if (yieldType == static_cast<YieldTypes>(-1)) yieldType = analysis.Yield;
    if (yieldType == static_cast<YieldTypes>(-1)) return false;

    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatPersonClass>& greatPeople =
        Definitions::GetGreatPersonClassDefinitions();
    const Game::GreatPeople& timeline = Game::GreatPeople::Get();
    FixedPoint bestCostPerson{-1};
    for (Definition::GreatPersonClass* const& greatPersonClass : greatPeople) {
        const GreatPersonClassTypes gpClass =
            static_cast<GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        const GreatPersonIndividualTypes gpIndividual = timeline.GetAvailablePersonByClass(gpClass);
        if (gpIndividual == static_cast<GreatPersonIndividualTypes>(-1)) continue;

        const FixedPoint patronCost{timeline.GetPatronizeCost(
            analysis.Player->GetID(), gpIndividual, yieldType)};
        bestCostPerson = bestCostPerson < patronCost ? patronCost : bestCostPerson;
    }

    const FixedPoint bonus = bestCostPerson.ScaleByPercentage(
        FixedPoint{data->m_amount}, nullptr);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        bonus * FixedPoint{0.5f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

// Linux XP2 RVA 0x20d44f0
bool AdjustPlayerValidBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const ValidBuildingData*>(baseData);
    if (!data) return false;

    FixedPointT<8> maxBuildingValue{0};
    if (analysis.Player) {
        const auto& cities = analysis.Player->GetCities();
        auto city = cities.begin();
        const auto end = cities.end();
        while (city != end) {
            const auto& currentCity = *city;
            const FixedPointT<8> value = ValueManager::Value(
                data->m_building, FixedPointT<8>{analysis.DiscountRate}, analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, currentCity, currentCity.GetLocation(), changes);
            maxBuildingValue = maxBuildingValue < value ? value : maxBuildingValue;
            ++city;
        }
    }

    analysis.ExpectedBonusValue += int(float(maxBuildingValue.AsInt()) * 1.5f);
    return true;
}

// Linux XP2 RVA 0x20d54a0
bool GrantFreeResourceVisibilityEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* const data = static_cast<const FreeResourceVisbilityData*>(baseData);
    if (!analysis.Player->GetResources().IsResourceVisible(data->m_resource)) {
        analysis.ExpectedBonusValue += 150;
    }
    return true;
}

// Linux XP2 RVA 0x20d7e30
bool AdjustPlayerYieldPerGreatPersonEffect::Analyze(
    GameModifierAnalysis & analysis, const AnalysisData * baseData, AiMapChanges &) const {
    const auto * data = static_cast<const YieldChangeData *>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;
    const int count = analysis.Player->GetResources().GetResourceAmount(
        data->m_resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, nullptr);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20d95e0
bool AdjustCitySpyYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const SpyYieldData*>(baseData);
    const auto value = ValueManager::NormalizeYields(data.m_percentage * FixedPoint{100}, data.m_yield, analysis.Player);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
