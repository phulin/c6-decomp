#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCost.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.inl"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::City::Commands::XP2 {

// Linux XP2 RVA 0x2704f30
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2704ff0
bool Purchase::CanStart(const GameCore::City::Instance* pkCity,
                        const GameCore::District::Instance*,
                        const GameCore::City::Commands::Command& kRequest,
                        bool bIsExclusionTest,
                        GameCore::City::Commands::ResultsType* pkResults) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (pkCity && pkParameters) {
        const auto& kQueue = pkCity->GetBuildQueue();
        const auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
        const auto& treasury = player.GetTreasury();
        const auto& religion = player.GetReligion();
        const auto& units = player.GetUnits();
        const auto cityID = pkCity->GetID();

        switch (pkParameters->eDirective) {
        case 2: {
            const auto ePurchaseYield = pkParameters->eYieldType;
            if (ePurchaseYield == YIELD_GOLD) {
                if (pkCity->GetGold().CanPurchaseDistricts()) {
                    if (pkCity->GetBuildQueue().CanZone(pkParameters->eDistrictType, bIsExclusionTest,
                                                        pkParameters->AsLocation(), pkResults)) {
                        const auto eDistrict = pkParameters->eDistrictType;
                        const auto* pkDistrict = pkCity->GetDistricts().GetDistrict(eDistrict, false);
                        if (pkDistrict && pkCity->GetDistricts().IsPillaged(pkDistrict)) return false;
                        if (bIsExclusionTest) return true;
                        const auto cityID = pkCity->GetID();
                        if (treasury.CanAffordDistrict(cityID, eDistrict)) return true;
                    }
                }
            } else if (ePurchaseYield == YIELD_FAITH) {
                auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
                const auto& kPlayerGovernors = Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
                if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetCanFaithPurchaseDistricts()) {
                    if (pkCity->GetBuildQueue().CanZone(pkParameters->eDistrictType, bIsExclusionTest,
                                                        pkParameters->AsLocation(), pkResults)) {
                        if (bIsExclusionTest) return true;
                        const auto cityID = pkCity->GetID();
                        const auto eDistrict = pkParameters->eDistrictType;
                        if (religion.CanAffordDistrict(cityID, eDistrict)) return true;
                    }
                }
            }
            break;
        }
        case 1: {
            if (kQueue.CanConstruct(pkParameters->eBuildingType, bIsExclusionTest,
                                    pkParameters->AsLocation(), pkResults, false, false, false, false, false)) {
                if (!pkCity->GetBuildings().IsPillaged(pkParameters->eBuildingType)) {
                    if (bIsExclusionTest) return true;
                    const auto eBuilding = pkParameters->eBuildingType;
                    const auto ePurchaseYield = pkParameters->eYieldType;
                    if (ePurchaseYield == YIELD_GOLD) return treasury.CanAffordBuilding(cityID, eBuilding);
                    return religion.CanAffordBuilding(cityID, eBuilding);
                }
            }
            break;
        }
        case 0: {
            GameCore::UnitTypes eUnit = pkParameters->eUnitType;
            GameCore::MilitaryFormationTypes eFormation = pkParameters->eMilitaryFormationType;
            if (kQueue.CanTrain(eUnit, bIsExclusionTest, pkResults, eFormation, false, true)) {
                if (bIsExclusionTest) return true;

                bool bCanPurchase = true;
                if (!pkCity->GetGold().CanPlaceUnit(eUnit)) {
                    if (pkResults) {
                        Localization::String message("LOC_CITY_UNIT_STACK_ILLEGAL");
                        Reporting::AddString(*pkResults, 0x87150719u, message);
                    }
                    bCanPurchase = false;
                }

                const GameCore::Definition::UnitReference pUnitInfo =
                    Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                if (!pUnitInfo) {
                    bCanPurchase = false;
                } else {
                    if (player.IsMajor() && !pkCity->GetBuildQueue().CanIgnoreStrategicResourceRequirements()) {
                        const GameCore::Definition::ResourceReference pResourceInfo =
                            pUnitInfo->GetStrategicResourceReference();
                        if (pResourceInfo) {
                            const auto* unitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                            if (unitXP2Info) {
                                const auto& kPlayerResources = player.GetResources();
                                ResourceTypes eResource = static_cast<ResourceTypes>(pResourceInfo->GetCollectionIndex());
                                int iAvailableResourceAmount = player.GetResources().GetResourceAmount(
                                    eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                                int iUnitResourceCost = pkCity->GetBuildQueue().GetUnitResourceCost(eUnit, eFormation);
                                if (iUnitResourceCost > iAvailableResourceAmount) {
                                    if (!pkResults) return false;
                                    Localization::String szString;
                                    if (iAvailableResourceAmount > 0) {
                                        {
                                            const Localization::String szLocalizedString = Localization::Lookup(
                                                "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL");
                                            szString = szLocalizedString;
                                        }
                                        szString << (iUnitResourceCost - iAvailableResourceAmount);
                                    } else {
                                        {
                                            const Localization::String szLocalizedString = Localization::Lookup(
                                                "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT");
                                            szString = szLocalizedString;
                                        }
                                        szString << iUnitResourceCost;
                                    }
                                    szString << pResourceInfo->GetName();
                                    String::Basic resourceIcon("[ICON_");
                                    resourceIcon.Append(pResourceInfo->GetTypeName());
                                    resourceIcon.Append("]");
                                    szString << resourceIcon.c_str();
                                    Reporting::AddString(*pkResults, 0x87150719u, szString);
                                    return false;
                                }
                            }
                        }
                    }
                }

                GameCore::YieldTypes ePurchaseYield = pkParameters->eYieldType;
                if (pUnitInfo && Definition::Utility::NameToFormationClassType(pUnitInfo->GetFormationClassHash()) !=
                    FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
                    if (ePurchaseYield == YIELD_GOLD && units.GetBannedProductionYield() == YIELD_GOLD) {
                        if (pkResults) {
                            Localization::String szString("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_GOLD");
                            Reporting::AddString(*pkResults, 0x87150719u, szString);
                        }
                        bCanPurchase = false;
                    }
                    if (ePurchaseYield == YIELD_FAITH && units.GetBannedProductionYield() == YIELD_FAITH) {
                        if (pkResults) {
                            Localization::String szString("LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_FAITH");
                            Reporting::AddString(*pkResults, 0x87150719u, szString);
                        }
                        bCanPurchase = false;
                    }
                }

                if (ePurchaseYield == YIELD_GOLD) {
                    if (!treasury.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                } else if (ePurchaseYield == YIELD_FAITH) {
                    if (!religion.CanAffordUnit(cityID, eUnit, eFormation)) bCanPurchase = false;
                }
                if (bCanPurchase) return true;
            }
            break;
        }
        case 4:
            if (Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x44f5fe2au)) {
                if (pkCity->GetGold().CanPurchasePlots(pkResults)) return true;
            }
            break;
        }
    }
    return false;
}

// Linux XP2 RVA 0x27057e0
void Purchase::Start(GameCore::City::Instance* pkCity,
                     GameCore::District::Instance* pkDistrict,
                     const GameCore::City::Commands::Command& kRequest) {
    const auto* pkParameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !pkParameters) return;

    auto& player = Context::Globals::GetPlayer(pkCity->GetOwner());
    auto& kQueue = pkCity->EditBuildQueue();
    const auto* pkMap = Context::Globals::GetMap();

    if (pkParameters->eDirective == 0) {
        GameCore::UnitTypes eUnit = pkParameters->eUnitType;
        GameCore::MilitaryFormationTypes eFormation = pkParameters->eMilitaryFormationType;
        const GameCore::Definition::UnitReference pUnitInfo =
            Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (pUnitInfo) {
            GameCore::Definition::ResourceReference strategicResource =
                pUnitInfo->GetStrategicResourceReference();
            if (strategicResource) {
                auto& resources = player.EditResources();
                const int iChange = kQueue.GetUnitResourceCost(eUnit, eFormation);
                resources.ChangeResourceAmount(static_cast<ResourceTypes>(strategicResource->GetCollectionIndex()),
                    ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iChange);
                Game::Climate::Manager::Edit().ConsumeResource(player.GetID(),
                    static_cast<ResourceTypes>(strategicResource->GetCollectionIndex()), iChange,
                    ResourceUsageType::RESOURCE_USAGE_UNIT);
            }
            const int iChange = pkCity->GetPopulationUnitCreated(eUnit);
            if (pkCity->GetPopulation() + iChange >= 2)
                pkCity->ChangePopulation(iChange);
        }
    } else if (pkParameters->eDirective == 1) {
        GameCore::BuildingTypes eBuilding = pkParameters->eBuildingType;
        for (GameCore::Definition::Building_ResourceCost* const pResourceCostInfo :
             Definitions::GetBuilding_ResourceCostDefinitions()) {
            if (!pResourceCostInfo) continue;
            if (!pResourceCostInfo->GetBuildingReference()) continue;
            if (!pResourceCostInfo->GetResourceReference()) continue;
            if (static_cast<uint>(eBuilding) != pResourceCostInfo->GetBuildingReference()->GetCollectionIndex())
                continue;
            ResourceTypes eResource = static_cast<ResourceTypes>(
                pResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            auto& kPlayerResources = player.EditResources();
            int iStartProductionCost = pResourceCostInfo->GetStartProductionCost();
            int iRequiredResourceAmount = Rules::Economic::Get().AdjustForGameSpeed(iStartProductionCost);
            kPlayerResources.ChangeResourceAmount(eResource,
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iRequiredResourceAmount);
            Game::Climate::Manager::Edit().ConsumeResource(player.GetID(), eResource, iRequiredResourceAmount,
                ResourceUsageType::RESOURCE_USAGE_BUILDING);
        }
    } else if (pkParameters->eDirective == 2 && pkParameters->eYieldType == static_cast<YieldTypes>(5)) {
        GameCore::DistrictTypes eDistrict = pkParameters->eDistrictType;
        GameCore::PlotCoord location = pkParameters->AsLocation();
        auto& religion = player.EditReligion();
        if (!location.IsValid() && kQueue.HasBeenPlaced(eDistrict)) {
            int iConstructionPlotIndex = kQueue.GetZoningPlot(eDistrict);
            const GameCore::Map::Plot::Instance* pkConstructionPlot = pkMap->GetPlot(iConstructionPlotIndex);
            if (pkConstructionPlot) location = pkConstructionPlot->GetLocation();
        }
        if (location.IsValid()) {
            const GameCore::Definition::DistrictReference pDistrictInfo =
                Definitions::GetDistrictDefinitions().At(static_cast<uint>(eDistrict));
            if (pDistrictInfo) {
                GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
                GameCore::Map::Plot::Instance* pkDistrictPlot = Context::Globals::EditMap()->EditPlot(location);
                if (pkDistrictPlot) {
                    GameCore::YieldTypes ePurchaseYield = pkParameters->eYieldType;
                    int iGoldCost = pkCity->GetGold().GetDistrictPurchaseCost(ePurchaseYield, eDistrict);
                    religion.ChangeFaithBalance(FixedPointT<8u>(-iGoldCost));
                    kQueue.CreateDistrict(eDistrict, location, 100);
                    Reporting::Event::Send(Reporting::Event::Type(0x418bc436u, 0x080d3734u),
                        pkCity->GetComponentID(), pkCity->GetLocation(), static_cast<int>(eDistrict), 0);
                    BaseHandler::Start(pkCity, pkDistrict, kRequest);
                }
            }
        }
    }

    if (pkParameters->eDirective == 2 && pkParameters->eYieldType == static_cast<YieldTypes>(5)) return;
    GameCore::City::Commands::XP1::Purchase::Start(pkCity, pkDistrict, kRequest);
}

// Linux XP2 RVA 0x2704f60
GameCore::City::Commands::XP2::Purchase * Purchase::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_CITY_COMMANDS("XP2_City_Commands_Purchase.cpp"),
        47, 51, 0) Purchase();
}

} // namespace GameCore::City::Commands::XP2
