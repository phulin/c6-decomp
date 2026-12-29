#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Event_Units.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c41200
void AdjustParent(Instance * pkInstance, const GameCore::PlotCoord & kLocation) {
    bool bIsReparented = false;
    if (pkInstance->GetDomain() != GameCore::DomainTypes::DOMAIN_AIR ||
        pkInstance->GetFormationClass() != GameCore::FormationClassTypes::FORMATION_CLASS_AIR) return;

    GameCore::ObjectPairing::Manager & kPairingMgr =
        GameCore::ObjectPairing::Manager::GetInstance();
    const GameCore::Map::Plot::Instance * pDestinationPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(kLocation);

    GameCore::Player::DistrictID kID = pDestinationPlot->GetCityAttributes().GetDistrict();
    if (kID.IsValid() && pkInstance->GetOwner() == kID.GetOwner()) {
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(kID.GetOwner());
        GameCore::District::Instance * pkDistrict = kPlayer.GetDistricts().Find(kID.GetID());
        if (pkDistrict && pkDistrict->GetAirSlots() > 0 &&
            pkDistrict->GetAirUnitCount() < pkDistrict->GetAirSlots()) {
            kPairingMgr.MoveChild(pkDistrict->GetComponentID(), pkInstance->GetComponentID());
            bIsReparented = true;
        }
    }

    if (!bIsReparented && pDestinationPlot &&
        pDestinationPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
        pDestinationPlot->GetImprovementOwner() == pkInstance->GetOwner()) {
        const GameCore::Definition::ImprovementReference & improvementDef =
            GameCore::Definitions::GetImprovementDefinitions().At(
                static_cast<uint>(pDestinationPlot->GetImprovementType()));
        const int airSlotCount = improvementDef->GetAirSlots();
        if (airSlotCount > 0) {
            if (airSlotCount > kPairingMgr.GetNumChildren(pDestinationPlot->GetImprovementID())) {
                bIsReparented = kPairingMgr.MoveChild(pDestinationPlot->GetImprovementID(),
                                                      pkInstance->GetComponentID());
            }
        }
    }

    if (!bIsReparented) {
        const GameCore::Map::UnitContainer & kUnits =
            GameCore::Context::Globals::GetMap()->GetUnits();
        const GameCore::Map::ComponentIDFixedVector & kUnitList = kUnits.GetUnits(kLocation, 0u);
        auto itr = kUnitList.begin();
        for (; itr != kUnitList.end(); ++itr) {
            if (!itr->IsValid()) continue;

            GameCore::Player::Instance & kPlayer =
                GameCore::Context::Globals::GetPlayer(itr->GetOwner());
            if (kPlayer.GetID() != pkInstance->GetOwner()) continue;

            GameCore::Unit::Instance * pkUnit = kPlayer.GetUnits().Find(itr->GetID());
            if (!pkUnit || pkUnit->GetAirSlots() <= 0) continue;

            const int airSlotCount = pkUnit->GetAirSlots();
            if (airSlotCount > kPairingMgr.GetNumChildren(pkUnit->GetComponentID())) {
                GameCore::ObjectPairing::Manager & kPairingMgr =
                    GameCore::ObjectPairing::Manager::GetInstance();
                kPairingMgr.MoveChild(pkUnit->GetComponentID(), pkInstance->GetComponentID());
            }
        }
    }
}

} // namespace GameCore::Unit

namespace GameCore::Rules::Improvements { Instance& Get(); }
namespace GameCore::Rules::Diplomacy { Instance& Get(); }
namespace GameCore::Rules::Units { Instance& Get(); }
namespace GameCore::Rules::Players { Instance& Get(); }

// Linux XP2 RVA 0x2c41520
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Unit::Instance* unit, const GameCore::PlotCoord& where, uint options, uint validation) {
    auto result = VALID_LOCATION;
    const auto previous = unit->GetLocation();
    if (options & PLACEMENT_MOVEMENT_IS_JUMP) options |= PLACEMENT_ADJACENT_IS_MOVE;
    auto destination = where;
    if (options & PLACEMENT_VALIDATE_LOCATION) {
        GameCore::PlotCoord alternate;
        result = IsValidLocation(unit, destination, validation, &alternate,
                                 static_cast<int>(PLACEMENT_RANGES::NO_RANGE_LIMIT), {});
        if (result == INVALID_LOCATION) return result;
        if (result == VALID_ALTERNATE_LOCATION) destination = alternate;
    }
    const auto previousLocation = unit->GetLocation();
    auto* map = GameCore::Context::Globals::EditMap();
    if (map) {
        auto& localVisibility = GameCore::Context::Globals::GetLocalPlayerVisibility();
        auto& mapUnits = map->EditUnits();
        const auto unitID = unit->GetComponentID();
        bool previousVisible = false;
        const bool previousEmbarked = unit->IsEmbarked();
        uint previousLayer = UINT_MAX;
        if (previousLocation.IsValid()) {
            if (localVisibility.IsVisible(previousLocation) && localVisibility.IsVisible(unit)) {
                previousVisible = true;
            }
            previousLayer = mapUnits.RemoveUnit(unitID, previousLocation.x, previousLocation.y, UINT_MAX);
            if (previousLayer != UINT_MAX) {
                if (previousLayer == 0) {
                    --map->EditPlot(previousLocation.x, previousLocation.y)->m_kVariants.m_cUnitCount;
                }
                if (!destination.IsValid())
                    GameCore::Unit::Sight::Manager::UpdateMap(unit, previousLocation, false);
            }
        }
        unit->SetLocation(destination);
        if (unit->EditFormation()) unit->EditFormation()->m_kLocation = destination;
        if (unit->GetLocation().IsValid()) {
            auto stateChange = GameCore::UnitStateTypes::NO_UNIT_STATE;
            {
                const auto* destinationPlot = map->GetPlot(destination);
                const bool newLocationIsWater = destinationPlot->IsWater() &&
                    (!destinationPlot->HasCityAttributes() ||
                     !destinationPlot->GetCityAttributes().IsDomainValid(unit->GetDomain()));
                if (newLocationIsWater) {
                    if (unit->CanEmbark() && !previousEmbarked)
                        stateChange = GameCore::UnitStateTypes::UNIT_EMBARKED;
                } else if (previousEmbarked) {
                    stateChange = GameCore::UnitStateTypes::UNIT_DISEMBARKED;
                }
            }
            const uint mapLayer = previousLayer != UINT_MAX ? previousLayer :
                GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(unit);
            mapUnits.AddUnit(unitID, destination.x, destination.y, mapLayer);
            if (mapLayer == 0) ++map->EditPlot(destination)->m_kVariants.m_cUnitCount;

            const int charges = unit->GetBuildCharges() > unit->GetReligion().GetSpreadCharges()
                ? unit->GetBuildCharges()
                : unit->GetReligion().GetSpreadCharges();
            if (!previousLocation.IsValid()) {
                bool observerCanSee = true;
                if (unit->GetDefinition()->IsTeamVisibility()) {
                    observerCanSee = GameCore::Rules::Players::Get().AreOnSameTeam(
                        GameCore::Context::Globals::GetLocalObserver(), unit->GetOwner());
                }
                GameCore::Reporting::Event::Send(0xb8515a41,
                    GameCore::Reporting::Value(0xf0548bb7, unitID),
                    GameCore::Reporting::Value(0x8c468e3c, unit->GetLocation()),
                    GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(mapLayer)),
                    GameCore::Reporting::Value(0xa1fbc372, charges),
                    GameCore::Reporting::Value(0x15808e44, static_cast<uint>(stateChange)),
                    GameCore::Reporting::Value(0x6e3a8f43, observerCanSee));
            }

            bool currentlyVisible = false;
            auto revealedState = GameCore::RevealedState::NOT_REVEALED;
            const auto& ownerVisibility = GameCore::Context::Globals::GetPlayerVisibility(unitID.GetPlayer());
            const auto localPlayer = GameCore::Context::Globals::GetLocalPlayer();
            if (localPlayer == unitID.GetPlayer() ||
                (ownerVisibility.HasOutgoingVisibilityTo(localPlayer) &&
                 !ownerVisibility.HasOutgoingVisibilityBlocker(localPlayer))) {
                currentlyVisible = true;
                revealedState = GameCore::RevealedState::REVEALED_VISIBLE;
            } else if (localVisibility.IsVisible(destination) && localVisibility.IsVisible(unit)) {
                currentlyVisible = true;
                revealedState = localVisibility.GetRevealedState(destination);
            }
            if (currentlyVisible != previousVisible && currentlyVisible) {
                CompleteMovement(unit);
                if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                    GameCore::Reporting::Event::Send(0xc1300ee7,
                        GameCore::Reporting::Value(0xf0548bb7, unitID),
                        GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(revealedState)),
                        GameCore::Reporting::Value(0x6e05ff7, !previousLocation.IsValid()));
                }
            }

            if (stateChange != GameCore::UnitStateTypes::NO_UNIT_STATE) {
                CompleteMovement(unit);
                const bool embarked = stateChange == GameCore::UnitStateTypes::UNIT_EMBARKED;
                if (unit->IsEmbarked() != embarked) {
                    unit->SetEmbarked(embarked);
                    GameCore::Rules::Placement::GetInstance().EmbarkedStateChange(unit, embarked, previousLocation.IsValid());
                }
            }

            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR && previousLocation.IsValid()) {
                if (options & PLACEMENT_ADJACENT_IS_MOVE) {
                    unit->SetNeedsMovementCompletion(true);
                    if (options & PLACEMENT_MOVEMENT_IS_CHILD) {
                        const auto parent = GameCore::ObjectPairing::Manager::GetInstance().GetParent(
                            unit->GetComponentID());
                        GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                            unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                            currentlyVisible, static_cast<uint>(stateChange), parent).Get());
                    } else {
                        GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                            unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                            currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
                    }
                } else {
                    CompleteMovement(unit);
                    GameCore::Reporting::Event::Send(0x9deb82e7, unitID, unit->GetLocation());
                }
            } else if ((options & PLACEMENT_MOVEMENT_IS_JUMP) && previousLocation.IsValid()) {
                unit->SetNeedsMovementCompletion(true);
                GameCore::Reporting::Event::Send(0xcc6f2070, GameCore::Reporting::Event::UnitMoved(
                    unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                    currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
            } else if ((options & PLACEMENT_ADJACENT_IS_MOVE) &&
                       previousLocation.IsValid() && GameCore::Context::Globals::GetMap()->GetPlotDistance(
                           previousLocation, unit->GetLocation()) == 1) {
                unit->SetNeedsMovementCompletion(true);
                GameCore::Reporting::Event::Send(0xbe121408, GameCore::Reporting::Event::UnitMoved(
                    unitID, unit->GetLocation(), previousVisible || currentlyVisible,
                    currentlyVisible, static_cast<uint>(stateChange), GameCore::Player::ComponentID()).Get());
            } else {
                CompleteMovement(unit);
                GameCore::Reporting::Event::Send(0x9deb82e7, unitID, unit->GetLocation());
            }
            if (currentlyVisible != previousVisible && !currentlyVisible) {
                CompleteMovement(unit);
                if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                    GameCore::Reporting::Event::Send(0xc1300ee7, unitID, static_cast<int>(revealedState));
                }
            } else if (stateChange != GameCore::UnitStateTypes::NO_UNIT_STATE) {
                CompleteMovement(unit);
            }

            GameCore::Unit::Sight::Manager::UpdateMap(unit, destination, true);
            GameCore::Rules::Improvements::Get().UnitMoved(unit, previousLocation);
            unit->SetFortifyTurns(0);
            auto* postMovePlot = map->GetPlot(destination);
            if (postMovePlot) {
                if (postMovePlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
                    const auto& improvement = GameCore::Definitions::GetImprovementDefinitions().At(
                        static_cast<uint>(postMovePlot->GetImprovementType()));
                    if (improvement->GetGrantFortification() > 0 &&
                        !postMovePlot->IsImprovementPillaged())
                        unit->SetFortifyTurns(improvement->GetGrantFortification());
                } else {
                    GameCore::City::BuildingTypeArray buildings;
                    const auto* city = GameCore::City::CManager::GetCity(postMovePlot->GetCityAttributes().GetOwningCity());
                    if (city) {
                        city->GetBuildings().GetBuildingsAtLocation(postMovePlot->GetIndex(), buildings);
                        for (const auto buildingType : buildings) {
                            const auto& building = GameCore::Definitions::GetBuildingDefinitions().At(
                                static_cast<uint>(buildingType));
                            if (building->GetGrantFortification() > 0)
                                unit->SetFortifyTurns(building->GetGrantFortification());
                        }
                    }
                }
            }
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitMoved.Dispatch(
                unit, previousLocation, destination);
            if (postMovePlot) {

                const auto& destinationAttributes = postMovePlot->GetCityAttributes();
                if (destinationAttributes.IsCity()) {
                    if (auto* city = GameCore::City::CManager::EditCity(destinationAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x89facdc3, unitID,
                                                     destinationAttributes.GetOwningCity());
                } else if (destinationAttributes.GetDistrictType() !=
                           static_cast<GameCore::DistrictTypes>(-1)) {
                    if (auto* city = GameCore::City::CManager::EditCity(destinationAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0xc1f57315, unitID,
                                                     destinationAttributes.GetDistrict());
                }
                GameCore::Rules::Combat::Get().CheckForSiegeNear(unit->GetLocation(), unit->GetOwner());
            }
            if (const auto* previousPlot = map->GetPlot(previousLocation)) {
                const auto& previousAttributes = previousPlot->GetCityAttributes();
                if (previousAttributes.IsCity()) {
                    if (auto* city = GameCore::City::CManager::EditCity(previousAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x8ee31e6f, unitID, previousAttributes.GetOwningCity());
                } else if (previousAttributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
                    if (auto* city = GameCore::City::CManager::EditCity(previousAttributes.GetOwningCity()))
                        city->EditCulturalIdentity().DoCityUnitChanged();
                    GameCore::Reporting::Event::Send(0x4ce3627a, unitID, previousAttributes.GetDistrict());
                }
            }

            GameCore::Rules::Placement::GetInstance().AwardPostMoveBonuses(unit, destination);
            GameCore::Rules::Placement::GetInstance().NotifyBarbarianApproach(unit, destination);
            GameCore::Rules::Diplomacy::Get().UnitMoved(unit, previousLocation);
            GameCore::Rules::Units::Get().UnitMoved(unit, previousLocation);
        }
    } else {
        unit->SetLocation(destination);
        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitMoved.Dispatch(unit, previousLocation, destination);
    }
    return result;
}

// Linux XP2 RVA 0x2c424c0
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::IsValidLocation(
    const GameCore::Unit::Instance* unit, const GameCore::PlotCoord& location, uint options,
    GameCore::PlotCoord* output, int range, TerritoryCheckFunc check) {
    auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const bool mustUseAlternate = options & VALIDATE_FIND_ALTERNATE;
    const bool allowSeaOnLand = options & VALIDATE_LAND_SEA_FORMATION;
    const bool ignoreStacking = options & VALIDATE_IGNORE_STACKING;
    bool invalid = plot == nullptr;
    if (!mustUseAlternate && plot) {
        if (plot->IsImpassable()) invalid = true;
        if (unit->GetInvalidTerrain(plot->GetTerrainType())) invalid = true;
        const auto domain = unit->GetDomain();
        if (domain == GameCore::DomainTypes::DOMAIN_SEA) {
            if (!plot->IsWater() && !allowSeaOnLand) {
                if (!plot->HasCityAttributes() || !plot->GetCityAttributes().IsDomainValid(domain)) invalid = true;
            }
        } else if (domain == GameCore::DomainTypes::DOMAIN_LAND) {
            if (plot->IsWater() && !unit->CanEmbark()) {
                if (!plot->HasCityAttributes() || !plot->GetCityAttributes().IsDomainValid(domain)) invalid = true;
            }
        }

        const auto* definition = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()));
        if (definition && definition->IsSpy() &&
            plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1)) {
            invalid = true;
        }
        const auto plotOwner = plot->GetOwner();
        const auto owner = unit->GetOwner();
        if (!invalid && plotOwner != static_cast<GameCore::PlayerTypes>(-1) && plotOwner != owner) {
            const auto type = unit->GetType();
            const auto& destinationPlayer = GameCore::Context::Globals::GetPlayer(plotOwner);
            if (destinationPlayer.GetDiplomacy().IsBlockedEntry(type)) invalid = true;
        }
        uint combatOptions = 0x108;
        if (ignoreStacking) combatOptions |= 1;
        const auto* defender = GameCore::Combat::Manager::GetBestDefender(
            location, static_cast<GameCore::PlayerTypes>(-1), owner, unit, combatOptions);
        if (defender) {
            if (!(options & VALIDATE_ALLOW_ATTACK)) invalid = true;
            if (unit->IsEmbarked() && defender->IsEmbarked()) invalid = true;
        }
        if (check) invalid |= check(plot, unit, definition);
        if (!invalid && plotOwner != static_cast<GameCore::PlayerTypes>(-1) && plotOwner != owner &&
            definition && !definition->IsSpy() && !definition->IsMakeTradeRoute()) {
            const auto& player = GameCore::Context::Globals::GetPlayer(owner);
            const bool atWar = player.GetDiplomacy().IsAtWarWith(plotOwner);
            if ((options & (VALIDATE_ALLOW_ATTACK | VALIDATE_ALLOW_DECLARE_WAR)) !=
                    (VALIDATE_ALLOW_ATTACK | VALIDATE_ALLOW_DECLARE_WAR) && !atWar) {
                if (!unit->GetMovementModifiers().IsEnterForeignLands() &&
                    !player.GetDiplomacy().HasOpenBordersFrom(plotOwner) &&
                    GameCore::Context::Globals::GetPlayer(plotOwner).GetDiplomacy().CanEnforceBorders()) {
                    invalid = true;
                } else if (plot->GetCityAttributes().GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
                    const auto* district = GameCore::City::CManager::GetDistrict(plot->GetCityAttributes().GetDistrict());
                    if (district && district->GetBaseDefenseStrength() > FixedPointT<8>(0)) invalid = true;
                }
            } else if (atWar) {
                const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
                if (district && district->IsDefensible()) {
                    if (unit->GetRangedCombat() > unit->GetCombat(false) ||
                        unit->GetBombardCombat() > unit->GetCombat(false) ||
                        (options & VALIDATE_NO_DEFENSIBLE_DISTRICTS)) {
                        invalid = true;
                    } else if (unit->IsCombat()) {
                        if (!(options & VALIDATE_ALLOW_ATTACK)) invalid = true;
                    }
                }
            }
            if (unit->IsBarbarian() && unit->GetBarbarianTribeIndex() >= 0) {
                const auto& manager = GameCore::Barbarian::Manager::Get();
                const auto& clans = GameCore::Barbarian::Manager::Get().GetClansManager();
                if (clans.IsActive()) {
                    const auto* tribe = manager.GetTribe(unit->GetBarbarianTribeIndex());
                    if (tribe && tribe->GetPlayerBribeTurnsRemaining(plotOwner) > 0 &&
                        !clans.IsClanExcludeUnitType(unit->GetType())) {
                        invalid = true;
                    }
                }
            }
        }
    }

    if (!mustUseAlternate && !(options & VALIDATE_ALLOW_ALTERNATE) && invalid) return INVALID_LOCATION;
    if (mustUseAlternate || invalid) {
        if (range == static_cast<int>(PLACEMENT_RANGES::NO_RANGE_LIMIT)) range = 10;
        plot = FindAlternateLocation(unit, location, range, true, check);
        if (!output || !plot) return INVALID_LOCATION;
        *output = plot->GetLocation();
        return VALID_ALTERNATE_LOCATION;
    }
    if (output) *output = plot->GetLocation();
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42ab0
void GameCore::Unit::Placement::CompleteMovement(GameCore::Unit::Instance* unit) {
    if (unit->GetNeedsMovementCompletion()) {
        unit->SetNeedsMovementCompletion(false);
        GameCore::Reporting::Event::Send(0x6e7ef927, unit->GetComponentID(), unit->GetLocation());
    }
}

// Linux XP2 RVA 0x2c42b10
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Set(
    GameCore::Formation::Instance* formation, const GameCore::PlotCoord& where,
    uint options, uint validation) {
    GameCore::Unit::Instance* unit = nullptr;
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    for (uint index = 0; index < count; ++index) {
        unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) {
            const auto result = Set(unit, where, options, validation);
            if (result != VALID_LOCATION) return result;
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42bb0
void GameCore::Unit::Placement::Remove(GameCore::Unit::Instance* unit) {
    GameCore::PlotCoord kLocation = unit->GetLocation();
    if (!kLocation.IsValid()) return;
    auto* map = GameCore::Context::Globals::EditMap();
    if (!map) return;
    auto& units = map->EditUnits();
    GameCore::Player::UnitID kUnitID = unit->GetComponentID();
    bool bWasOnLayer0 = units.IsUnitAt(kUnitID, kLocation.x, kLocation.y, 0);
    if (units.RemoveUnit(kUnitID, kLocation.x, kLocation.y, UINT_MAX) == UINT_MAX) return;
    if (bWasOnLayer0) {
        --map->EditPlot(kLocation.x, kLocation.y)->m_kVariants.m_cUnitCount;
    }
    GameCore::Unit::Sight::Manager::UpdateMap(unit, kLocation, false);
    unit->SetLocation(GameCore::PlotCoord());
    GameCore::Reporting::Event::Send(0xd8adfd71, kUnitID);
    const auto* plot = map->GetPlot(kLocation);
    if (!plot) return;
    const auto& attributes = plot->GetCityAttributes();
    if (attributes.IsCity()) {
        GameCore::Reporting::Event::Send(0x8ee31e6f, kUnitID, attributes.GetOwningCity());
    } else if (attributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
        GameCore::Reporting::Event::Send(0x4ce3627a, kUnitID, attributes.GetDistrict());
    }
}

// Linux XP2 RVA 0x2c42d70
const GameCore::Map::Plot::Instance* GameCore::Unit::Placement::FindAlternateLocation(
    const GameCore::Unit::Instance* unit, const GameCore::PlotCoord& center, int range,
    bool notOriginalHex, TerritoryCheckFunc check) {
    auto* map = GameCore::Context::Globals::GetMap();
    const auto& visibility =
        GameCore::Context::Globals::GetPlayerVisibility(unit->GetOwner());
    uint layer = unit->GetLocationLayer();
    if (layer == UINT_MAX) {
        layer = GameCore::Rules::Placement::GetInstance().GetDefaultMapLayer(unit->GetType());
    }
    const auto* initialPlot = map->GetPlot(center);
    if (!initialPlot) return nullptr;
    int favorAreaID = initialPlot->GetArea()->GetID();
    if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA && !initialPlot->IsWater()) {
        const auto* waterPlot = map->GetPlot(map->GetTerrainBuilder().GetClosestWater(center,
            GameCore::Map::Terrain::Builder::WaterSearchOptions::AnyWaterAnyDepthFavorOcean, -1));
        if (waterPlot) favorAreaID = waterPlot->GetAreaID();
    }
    const GameCore::Map::Plot::Instance* bestPlot = nullptr;
    int bestValue = INT_MAX;
    for (int dx = -range; dx <= range; ++dx) {
        for (int dy = -range; dy <= range; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(center, dx, dy, range);
            if (plot && (!notOriginalHex || dx != 0 || dy != 0)) {
                if (IsValidLocation(unit, plot->GetLocation(), VALIDATE_NO_DEFENSIBLE_DISTRICTS, nullptr,
                                    INT_MAX, check) != INVALID_LOCATION) {
                    if (visibility.IsRevealed(plot->GetLocation())) {
                        const auto& plotUnits = map->GetUnits().GetUnits(plot->GetLocation(), layer);
                        bool bIsValid = true;
                        for (const auto& plotUnitId : plotUnits) {
                            if (plotUnitId.GetOwner() != unit->GetOwner() ||
                                (plotUnitId != unit->GetComponentID() &&
                                 AreUnitsOfSameType(unit, GameCore::Unit::CManager::GetUnit(plotUnitId), false))) {
                                bIsValid = false;
                                break;
                            }
                        }
                        if (bIsValid) {
                            int value = map->GetPlotDistance(center, plot->GetLocation());
                            if (plot->GetArea()->GetID() != favorAreaID) value *= 3;
                            if (value < bestValue) {
                                bestValue = value;
                                bestPlot = plot;
                            }
                        }
                    }
                }
            }
        }
    }
    return bestPlot;
}

// Linux XP2 RVA 0x2c43140
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::IsValidLocation(
    const GameCore::Formation::Instance* formation, const GameCore::PlotCoord& where,
    uint options, GameCore::PlotCoord* output, int range, TerritoryCheckFunc check) {
    GameCore::Unit::Instance* unit = nullptr;
    const auto owner = formation->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    const uint count = formation->GetUnitCount();
    for (uint index = 0; index < count; ++index) {
        unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) {
            const auto result = IsValidLocation(unit, where, options, output, range, check);
            if (result != VALID_LOCATION) return result;
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c43240
bool GameCore::Unit::Placement::AreUnitsOfSameType(
    const GameCore::Unit::Instance* first, const GameCore::Unit::Instance* second, bool) {
    auto& manager = GameCore::Unit::Manager::Edit();
    return manager.AreTheSameType(first->GetType(), second->GetType());
}

// Linux XP2 RVA 0x2c432a0
uint GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
    const GameCore::Unit::Instance* unit, const GameCore::Map::ComponentIDFixedVector& units,
    bool pretendEmbarked) {
    const auto owner = unit->GetOwner();
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(owner);
    const auto& diplomacy = player.GetDiplomacy();
    int numberOfSameType = 0;
    for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = units.begin(); itr != units.end(); ++itr) {
        const auto* loopUnit = GameCore::Unit::CManager::GetUnit(*itr);
        if (!loopUnit) continue;
        if (diplomacy.IsAtWarWith(loopUnit->GetOwner())) continue;
        if (owner != loopUnit->GetOwner() || AreUnitsOfSameType(unit, loopUnit, pretendEmbarked)) {
            if (loopUnit->IsCargo()) continue;
            const auto* definition = loopUnit->GetDefinition();
            if (definition && definition->IsMakeTradeRoute()) continue;
            if (definition && definition->IsSpy()) continue;
            if (!GameCore::Rules::Combat::Get().AreRivalUnits(unit, loopUnit))
                ++numberOfSameType;
        }
    }
    return numberOfSameType;
}

// Linux XP2 RVA 0x2c433f0
uint GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units,
    bool pretendEmbarked) {
    const auto owner = formation->GetOwner();
    const uint count = formation->GetUnitCount();
    uint best = 0;
    for (uint index = 0; index < count; ++index) {
        const uint unitID = formation->GetUnitID(index);
        const auto* unit = GameCore::Context::Globals::GetPlayer(owner).GetUnits().Find(unitID);
        if (unit && !unit->IsDelayedDeath()) {
            const uint current = GetFriendlyUnitsOfTypeCount(unit, units, pretendEmbarked);
            if (current > best) best = current;
        }
    }
    return best;
}

// Linux XP2 RVA 0x2c434b0
uint GameCore::Unit::Placement::GetVisibleOpposingUnits(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    GameCore::Unit::ConstInstanceArray* output) {
    output->clear();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (players.IsValid(player)) {
        const auto& visibility = GameCore::Context::Globals::GetMap()->GetPlayerVisibility(player);
        for (auto itr = units.begin(); itr != units.end(); ++itr) {
            const auto* loopUnit = GameCore::Unit::CManager::GetUnit(*itr);
            if (loopUnit && loopUnit->GetOwner() != player) {
                if (!loopUnit->HasHiddenVisibility()) {
                    output->push_back(loopUnit);
                } else if (visibility.IsLayerVisible(loopUnit->GetLocation(),
                               GameCore::Context::Globals::GetPlayerVisibility().GetHiddenVisibilityLayerID(
                                   static_cast<GameCore::HiddenVisibilityTypes>(0)))) {
                    output->push_back(loopUnit);
                }
            }
        }
    }
    return output->size();
}

// Linux XP2 RVA 0x2c435a0
uint GameCore::Unit::Placement::GetVisibleOpposingUnits(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units,
    GameCore::Unit::InstanceArray* output) {
    output->clear();
    const auto& players = GameCore::Player::Manager::GetInstance();
    if (players.IsValid(player)) {
        const auto& visibility = GameCore::Context::Globals::GetMap()->GetPlayerVisibility(player);
        for (auto itr = units.begin(); itr != units.end(); ++itr) {
            auto* loopUnit = GameCore::Unit::CManager::EditUnit(*itr);
            if (loopUnit && loopUnit->GetOwner() != player) {
                if (!loopUnit->HasHiddenVisibility()) {
                    output->push_back(loopUnit);
                } else if (visibility.IsLayerVisible(loopUnit->GetLocation(),
                               GameCore::Context::Globals::GetPlayerVisibility().GetHiddenVisibilityLayerID(
                                   static_cast<GameCore::HiddenVisibilityTypes>(0)))) {
                    output->push_back(loopUnit);
                }
            }
        }
    }
    return output->size();
}

// Linux XP2 RVA 0x2c43690
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units) {
    if (formation) {
        GameCore::Unit::ConstInstanceArray opposing;
        if (GetVisibleOpposingUnits(formation->GetOwner(), units, &opposing)) {
            if (GameCore::Rules::Combat::Get().HasEnemyUnit(formation->GetOwner(), opposing)) return true;
            if (GameCore::Rules::Combat::Get().HasRivalUnit(formation, opposing)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c43730
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    GameCore::PlayerTypes player, const GameCore::Map::ComponentIDFixedVector& units) {
    GameCore::Unit::ConstInstanceArray opposing;
    if (GetVisibleOpposingUnits(player, units, &opposing) &&
        GameCore::Rules::Combat::Get().HasEnemyUnit(player, opposing)) return true;
    return false;
}

// Linux XP2 RVA 0x2c437b0
bool GameCore::Unit::Placement::HasVisibleEnemyUnit(
    const GameCore::Formation::Instance* formation, const GameCore::Map::ComponentIDFixedVector& units,
    bool* isCombatUnit) {
    if (formation) {
        GameCore::Unit::ConstInstanceArray opposing;
        if (GetVisibleOpposingUnits(formation->GetOwner(), units, &opposing)) {
            if (GameCore::Rules::Combat::Get().HasEnemyUnit(formation->GetOwner(), opposing, isCombatUnit)) return true;
            if (GameCore::Rules::Combat::Get().HasRivalUnit(formation, opposing, isCombatUnit)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c438f0
void GameCore::Unit::Placement::CompleteMovement(GameCore::Formation::Instance* formation) {
    const auto owner = formation->GetOwner();
    const uint count = formation->GetUnitCount();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
    for (uint index = 0; index < count; ++index) {
        auto* unit = player.GetUnits().Find(formation->GetUnitID(index));
        if (unit) CompleteMovement(unit);
    }
}

// Linux XP2 RVA 0x2c43960
void GameCore::Unit::Placement::CompleteMovement(GameCore::Player::ComponentID id) {
    if (id.IsValid() && id.GetType() == GameCore::Player::ComponentID::UNIT) {
        auto* unit = GameCore::Unit::CManager::EditUnit(id);
        if (unit) CompleteMovement(unit);
    }
}

// Linux XP2 RVA 0x2c42d50
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::Validate(
    const GameCore::Unit::Instance*, bool) {
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c42d60
GameCore::Unit::Placement::PLACEMENT_RESULT GameCore::Unit::Placement::ValidateRange(
    const GameCore::Unit::Instance*, int, bool) {
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2c43290
bool GameCore::Unit::Placement::CanShareLocation(
    const GameCore::Unit::Instance* first, const GameCore::Unit::Instance* second) {
    return false;
}
