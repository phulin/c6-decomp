#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Reconstruction/auto/GameEffects/Logging/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include <algorithm>
#include <memory>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace Serialization {

static const int VictoryManager_CurrentVersion = 3;

// Linux XP2 RVA 0x2a31790
OStream& operator<<(OStream& stream, const GameCore::Game::VictoryManager& value) {
    stream << VictoryManager_CurrentVersion;
    {
        const int32_t winningTeam = static_cast<int32_t>(value.m_WinningTeam);
        stream << winningTeam;
    }
    {
        const uint victoryHash = GameCore::Types::GetHash(value.m_WinningVictoryType);
        stream << victoryHash;
    }
    {
        const uint cachedProgressCount = static_cast<uint>(value.m_VictoryProgress.size());
        stream << cachedProgressCount;
    }
    for (const auto& cache : value.m_VictoryProgress) {
        stream << static_cast<int>(std::get<0>(cache));
        stream << GameCore::Types::GetHash(std::get<1>(cache));
        stream << std::get<2>(cache);
        stream << std::get<3>(cache);
    }
    return stream;
}

// Linux XP2 RVA 0x2a31870
IStream& operator>>(IStream& stream, GameCore::Game::VictoryManager& value) {
    int iVersion;
    stream >> iVersion;

    if (iVersion >= 2) {
        int32_t winningTeam = -1;
        stream >> winningTeam;
        value.m_WinningTeam = static_cast<GameCore::TeamTypes>(winningTeam);
    } else {
        GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
        stream >> ePlayer;
        GameCore::Player::Manager& pManager = GameCore::Context::Globals::GetPlayerManager();
        const GameCore::Player::Instance* pPlayer = pManager.GetValidPlayer(ePlayer);
        if (pPlayer) {
            value.m_WinningTeam = pPlayer->GetTeam();
        }
    }

    uint victoryHash;
    stream >> victoryHash;
    value.m_WinningVictoryType =
        GameCore::Types::GetIndex(static_cast<GameCore::VictoryTypes>(victoryHash));

    value.m_VictoryProgress.clear();
    if (iVersion >= 3) {
        uint cachedProgressCount = 0;
        stream >> cachedProgressCount;
        for (uint i = 0; i < cachedProgressCount; ++i) {
            int32_t iTeam = 0;
            uint cachedVictoryHash = 0;
            int current = 0;
            int total = 0;
            stream >> iTeam;
            stream >> cachedVictoryHash;
            stream >> current;
            stream >> total;

            GameCore::TeamTypes eTeam = static_cast<GameCore::TeamTypes>(iTeam);
            // XP2 reads the cached hash but uses the winning hash for each progress entry.
            GameCore::VictoryTypes eVictory = GameCore::Types::GetIndex(
                static_cast<GameCore::VictoryTypes>(victoryHash));
            value.m_VictoryProgress.emplace_back(eTeam, eVictory, current, total);
        }
    }

    if (value.m_WinningTeam != GameCore::TeamTypes::NO_TEAM) {
        for (GameCore::Game::VictoryManager::VictoryRequirement& victory :
             value.m_VictoryRequirements) {
            victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                victory.RequirementSetEventHandle);
        }
        value.m_VictoryRequirements.clear();
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Game {

// Linux XP2 RVA 0x2a31aa0
VictoryManager::VictoryManager()
    : m_Initialized(false),
      m_WinningTeam(static_cast<GameCore::TeamTypes>(-1)),
      m_WinningVictoryType(static_cast<GameCore::VictoryTypes>(-1)) {}

// Linux XP2 RVA 0x2a31b30
bool VictoryManager::Initialize() {
    if (m_Initialized) {
        return true;
    }

    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        // Linux XP2 RVA 0x2a34340
        auto listener = [this](const GameCore::Player::Instance * player) {
            InitializePlayer(player);
        };
        m_OnPlayerRevivedEventHandle = pGame->GetSignals().OnPlayerRevived.Subscribe(listener);
    }

    m_WinningTeam = static_cast<GameCore::TeamTypes>(-1);
    m_WinningVictoryType = static_cast<GameCore::VictoryTypes>(-1);
    const GameCore::Configuration::Game::Instance * pConfig =
        GameCore::Context::Globals::GetConfiguration();
    const Data::TypedVariantMap & values = pConfig->GetGameValues();

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    m_EnabledDefeats.clear();
    m_EnabledDefeats.resize(defeatDefinitions.GetCount(), false);
    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        const unsigned int key = Data::VariantManager::DefaultKeyCreator(defeat->GetTypeName());
        const Data::TypedVariant * variant = values.FindVariant(key);
        const bool enable = variant ? static_cast<bool>(variant->GetValue())
                                    : defeat->IsEnabledByDefault();
        m_EnabledDefeats[defeat->GetCollectionIndex()] = enable;
    }

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victoryDefinitions = GameCore::Definitions::GetVictoryDefinitions();
    m_EnabledVictories.clear();
    m_EnabledVictories.resize(victoryDefinitions.GetCount(), false);
    for (GameCore::Definition::Victory * const & victory : victoryDefinitions) {
        const unsigned int key = Data::VariantManager::DefaultKeyCreator(victory->GetTypeName());
        const Data::TypedVariant * variant = values.FindVariant(key);
        const bool enable = variant ? static_cast<bool>(variant->GetValue())
                                    : victory->IsEnabledByDefault();
        m_EnabledVictories[victory->GetCollectionIndex()] = enable;
    }

    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x2a31dc0
void VictoryManager::Uninitialize() {
    if (!m_Initialized) {
        return;
    }

    m_Initialized = false;
    if (GameCore::Context::Globals::GetGame()) {
        m_OnPlayerRevivedEventHandle.Unsubscribe();
    }

    m_EnabledDefeats.clear();
    m_EnabledVictories.clear();
    m_VictoryProgress.clear();

    for (DefeatRequirement & defeat : m_DefeatRequirements) {
        defeat.RequirementSet->GetOnStateChanged().Unsubscribe(
            defeat.RequirementSetEventHandle);
    }
    m_DefeatRequirements.clear();

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();
}

// Linux XP2 RVA 0x2a31f00
bool VictoryManager::InitializeGlobalDefeats() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameEffects::Instance * gameEffects = game->GetGameEffects();
    GameEffects::RequirementSystem & requirementSystem = gameEffects->GetRequirementSystem();
    std::shared_ptr<GameEffects::IModifierObject> gameObject =
        GameEffects::MakeGameObject(GameEffects::GameSubType::Base, 0);

    char szLogMsg[256] = {};
    GameEffects::Logging::LogMessage(std::string(szLogMsg));
    Platform::sprintf(szLogMsg, "Creating global defeat conditions.");
    GameEffects::Logging::LogMessage(std::string(szLogMsg));

    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        if (defeat->IsGlobal() && m_EnabledDefeats[defeat->GetCollectionIndex()]) {
            GameEffects::Logging::LogMessage(std::string(defeat->GetTypeName()));

            GameCore::DefeatTypes defeatType =
                static_cast<GameCore::DefeatTypes>(defeat->GetCollectionIndex());
            std::shared_ptr<GameEffects::IRequirementSet> requirement =
                requirementSystem.GetRequirementSet(
                    gameObject, gameObject, std::string(defeat->GetRequirementSetId()));
            if (requirement) {
                GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                    GameEffects::RequirementState, GameEffects::RequirementState),
                    GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                    requirement->GetOnStateChanged();
                // Linux XP2 RVA 0x2a34420
                auto listener = [this, defeatType](
                    const GameEffects::IRequirementSet * changed, GameEffects::RequirementState,
                    GameEffects::RequirementState) {
                    if (changed && changed->IsMet()) {
                        HandleGlobalDefeat(defeatType);
                    }
                };
                GameCore::Message::Handle handle = signal.Subscribe(listener);

                DefeatRequirement entry;
                entry.PlayerId = static_cast<GameCore::PlayerTypes>(-1);
                entry.DefeatType = defeatType;
                entry.RequirementSet = requirement;
                entry.RequirementSetEventHandle = std::move(handle);
                m_DefeatRequirements.emplace_back(std::move(entry));
            }
        }
    }

    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32320
void VictoryManager::CullRequirements() {
    for (DefeatRequirement & defeat : m_DefeatRequirements) {
        if (defeat.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet) {
            defeat.RequirementSet->GetOnStateChanged().Unsubscribe(
                defeat.RequirementSetEventHandle);
        }
    }
    m_DefeatRequirements.erase(
        std::remove_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
            // Linux XP2 RVA 0x2a346d0
            [](const DefeatRequirement & defeat) {
                return defeat.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet;
            }),
        m_DefeatRequirements.end());

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        if (victory.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet) {
            victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                victory.RequirementSetEventHandle);
        }
    }
    m_VictoryRequirements.erase(
        std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a346f0
            [](const VictoryRequirement & victory) {
                return victory.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet;
            }),
        m_VictoryRequirements.end());
}

// Linux XP2 RVA 0x2a32420
bool VictoryManager::InitializePlayer(const GameCore::Player::Instance * player) {
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) return true;
    if (player->IsBarbarian()) return true;
    if (player->IsFreeCities()) return true;
    if (!player->IsValid()) {
        return false;
    }

    GameCore::PlayerTypes playerId = player->GetID();
    GameCore::TeamTypes teamId = player->GetTeam();
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameEffects::Instance * gameEffects = game->GetGameEffects();
    GameEffects::RequirementSystem & requirementSystem = gameEffects->GetRequirementSystem();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victoryDefinitions = GameCore::Definitions::GetVictoryDefinitions();
    std::shared_ptr<GameEffects::IModifierObject> playerObject = GameEffects::MakeObject(player);

    char szLogMsg[256] = {};
    GameEffects::Logging::LogMessage(std::string(szLogMsg));

    if (player->IsMajor() && m_WinningTeam == static_cast<GameCore::TeamTypes>(-1)) {
        bool alreadyHasTeamReqs = std::any_of(
            m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a34460
            [&teamId](const VictoryRequirement & victory) {
                return victory.TeamId == teamId;
            });
        if (!alreadyHasTeamReqs) {
            Platform::sprintf(szLogMsg, "Creating Team VictoryRequirements - Team %i",
                              static_cast<int>(teamId));
            GameEffects::Logging::LogMessage(std::string(szLogMsg));

            std::shared_ptr<GameEffects::IModifierObject> teamObject = GameEffects::MakeObject(teamId);
            for (GameCore::Definition::Victory * const & victory : victoryDefinitions) {
                if (m_EnabledVictories[victory->GetCollectionIndex()]) {
                    GameEffects::Logging::LogMessage(std::string(victory->GetTypeName()));

                    GameCore::VictoryTypes victoryType =
                        static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex());
                    std::shared_ptr<GameEffects::IRequirementSet> requirement =
                        requirementSystem.GetRequirementSet(
                            teamObject, teamObject, std::string(victory->GetRequirementSetId()));
                    if (requirement) {
                        GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                            GameEffects::RequirementState, GameEffects::RequirementState),
                            GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                            requirement->GetOnStateChanged();
                        // Linux XP2 RVA 0x2a34540
                        auto listener = [this, teamId, victoryType](
                            const GameEffects::IRequirementSet * changed,
                            GameEffects::RequirementState, GameEffects::RequirementState) {
                            if (changed && changed->IsMet()) {
                                HandleTeamVictory(teamId, victoryType);
                            }
                        };
                        GameCore::Message::Handle handle = signal.Subscribe(listener);

                        VictoryRequirement entry;
                        entry.TeamId = teamId;
                        entry.VictoryType = victoryType;
                        entry.RequiresMultipleTeams = victory->IsRequiresMultipleTeams();
                        entry.RequirementSet = requirement;
                        entry.RequirementSetEventHandle = std::move(handle);
                        m_VictoryRequirements.emplace_back(std::move(entry));
                    }
                }
            }
        }
    }

    Platform::sprintf(szLogMsg, "Creating Player Defeat Requirements - Player %i",
                      static_cast<int>(playerId));
    GameEffects::Logging::LogMessage(std::string(szLogMsg));
    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        if (!defeat->IsGlobal() && m_EnabledDefeats[defeat->GetCollectionIndex()]) {
            GameEffects::Logging::LogMessage(std::string(defeat->GetTypeName()));

            GameCore::DefeatTypes defeatType =
                static_cast<GameCore::DefeatTypes>(defeat->GetCollectionIndex());
            std::shared_ptr<GameEffects::IRequirementSet> requirement =
                requirementSystem.GetRequirementSet(
                    playerObject, playerObject, std::string(defeat->GetRequirementSetId()));
            if (requirement) {
                GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                    GameEffects::RequirementState, GameEffects::RequirementState),
                    GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                    requirement->GetOnStateChanged();
                // Linux XP2 RVA 0x2a34650
                auto listener = [this, playerId, defeatType](
                    const GameEffects::IRequirementSet * changed, GameEffects::RequirementState,
                    GameEffects::RequirementState) {
                    if (changed && changed->IsMet()) {
                        HandlePlayerDefeat(playerId, defeatType);
                    }
                };
                GameCore::Message::Handle handle = signal.Subscribe(listener);

                DefeatRequirement entry;
                entry.PlayerId = playerId;
                entry.DefeatType = defeatType;
                entry.RequirementSet = requirement;
                entry.RequirementSetEventHandle = std::move(handle);
                m_DefeatRequirements.emplace_back(std::move(entry));
            }
        }
    }

    GameEffects::Logging::LogMessage(
        std::string("Finished creating victory/defeat requirements for player."));
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32d40
bool VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes defeat) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        definitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * const definition =
        definitions.Find(static_cast<unsigned int>(defeat));
    if (definition) return m_EnabledDefeats[definition->GetCollectionIndex()];
    return false;
}

// Linux XP2 RVA 0x2a32d90
bool VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes victory) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(victory));
    if (definition) return m_EnabledVictories[definition->GetCollectionIndex()];
    return false;
}

// Linux XP2 RVA 0x2a32de0
void VictoryManager::RetirePlayer(GameCore::PlayerTypes player) {
    HandlePlayerDefeat(player, static_cast<GameCore::DefeatTypes>(0));
}

// Linux XP2 RVA 0x2a32df0
void VictoryManager::HandlePlayerDefeat(GameCore::PlayerTypes defeatedPlayer,
                                        GameCore::DefeatTypes defeatType) {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::Instance * pDefeatedPlayer =
        kPlayerManager.GetValidPlayer(defeatedPlayer);
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeats = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * defeat =
        defeats.At(static_cast<unsigned int>(defeatType));
    if (!pDefeatedPlayer || !defeat) return;

    bool bShowDefeatDiplo = false;
    if (kPlayerManager.WasEverAlive(defeatedPlayer)) {
        GameCore::PlotCoord kDefeatLocation;
        const GameCore::City::Instance * pkCapital =
            pDefeatedPlayer->GetCities().GetCapitalCity();
        if (pkCapital) {
            kDefeatLocation = pkCapital->GetLocation();
        }
        if (!kDefeatLocation.IsValid()) {
            if (pDefeatedPlayer->GetUnits().GetCount()) {
                for (const GameCore::City::Instance & kCity : pDefeatedPlayer->GetCities()) {
                    kDefeatLocation = kCity.GetLocation();
                    if (kDefeatLocation.IsValid()) {
                        break;
                    }
                }
            }
            if (!kDefeatLocation.IsValid() && pDefeatedPlayer->GetUnits().GetCount()) {
                for (const GameCore::Unit::Instance & kUnit : pDefeatedPlayer->GetUnits()) {
                    kDefeatLocation = kUnit.GetLocation();
                    if (kDefeatLocation.IsValid()) {
                        break;
                    }
                }
            }
        }

        for (GameCore::Player::Instance * pkOtherPlayer : kPlayerManager.GetAlive()) {
            if (pkOtherPlayer->GetID() == defeatedPlayer || !pkOtherPlayer->IsHuman()) continue;

            Localization::String szMessage;
            Localization::String szSummary;
            if (pkOtherPlayer->GetDiplomacy().HasMet(defeatedPlayer)) {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_DEFEATED_MESSAGE"));
                szMessage << pDefeatedPlayer->GetName();
                szSummary = static_cast<const Localization::String &>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_DEFEATED_SUMMARY"));
                szSummary << pDefeatedPlayer->GetName();

                bool bPlayerWasAtWar = pkOtherPlayer->GetDiplomacy().IsAtWarWith(defeatedPlayer);
                if (pkOtherPlayer->GetID() == kPlayerManager.GetLocalPlayer() && bPlayerWasAtWar) {
                    bShowDefeatDiplo = true;
                    bPlayerWasAtWar = false;
                }
                GameCore::Reporting::Notification::Send(pkOtherPlayer->GetID(),
                    0x85ace716, szMessage, szSummary,
                    GameCore::Reporting::Value(0x8c468e3c, kDefeatLocation),
                    GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(defeatedPlayer)),
                    GameCore::Reporting::Value(0xa4e45887, true),
                    GameCore::Reporting::Value(0x2c48e22f, bPlayerWasAtWar));
            } else {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_UNMET_PLAYER_DEFEATED_MESSAGE"));
                if (pDefeatedPlayer->IsMinor()) {
                    szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                        "LOC_NOTIFICATION_UNMET_CITY_STATE_DEFEATED_SUMMARY"));
                } else {
                    szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                        "LOC_NOTIFICATION_UNMET_PLAYER_DEFEATED_SUMMARY"));
                }
                GameCore::Reporting::Notification::Send(pkOtherPlayer->GetID(),
                    0x85ace716,
                    GameCore::PlotCoord(), szMessage, szSummary);
            }
        }
    }

    for (DefeatRequirement & entry : m_DefeatRequirements) {
        if (entry.PlayerId == defeatedPlayer) {
            entry.RequirementSet->GetOnStateChanged().Unsubscribe(entry.RequirementSetEventHandle);
        }
    }

    GameCore::TeamTypes teamId = pDefeatedPlayer->GetTeam();
    bool destroyVictoryRequirements = true;
    for (GameCore::Player::Instance * pkOtherPlayer : kPlayerManager.GetAlive()) {
        if (pkOtherPlayer->GetTeam() == teamId && pkOtherPlayer->GetID() != defeatedPlayer) {
            destroyVictoryRequirements = false;
            break;
        }
    }
    if (destroyVictoryRequirements) {
        for (VictoryRequirement & victory : m_VictoryRequirements) {
            if (victory.TeamId == teamId) {
                victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                    victory.RequirementSetEventHandle);
            }
        }
        auto victories_it = std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a34710
            [teamId](const VictoryRequirement & victory) {
                return victory.TeamId == teamId;
            });
        m_VictoryRequirements.erase(victories_it, m_VictoryRequirements.end());
    }

    auto defeats_it = std::remove_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
        // Linux XP2 RVA 0x2a34720
        [defeatedPlayer](const DefeatRequirement & entry) {
            return entry.PlayerId == defeatedPlayer;
        });
    m_DefeatRequirements.erase(defeats_it, m_DefeatRequirements.end());

    {
        const auto& aliveMajors = kPlayerManager.GetAliveMajors();
        std::vector<GameCore::TeamTypes> teams;
        teams.reserve(aliveMajors.size());
        for (GameCore::Player::Instance * pkOtherPlayer : aliveMajors) {
            if (!pkOtherPlayer->IsAlive() || pkOtherPlayer->GetID() == defeatedPlayer) {
                continue;
            }
            teams.emplace_back(pkOtherPlayer->GetTeam());
        }
        ASL::StdLib::Sort::sort(teams.begin(), teams.end());
        auto it = std::unique(teams.begin(), teams.end());
        teams.erase(it, teams.end());
        const auto team_count = teams.size();
        if (team_count <= 1) {
            for (VictoryRequirement & victory : m_VictoryRequirements) {
                if (victory.RequiresMultipleTeams) {
                    victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                        victory.RequirementSetEventHandle);
                }
            }
            m_VictoryRequirements.erase(
                std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
                    // Linux XP2 RVA 0x2a34730
                    [](const VictoryRequirement & victory) {
                        return victory.RequiresMultipleTeams;
                    }),
                m_VictoryRequirements.end());
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().PlayerDefeated.Dispatch(
        defeatedPlayer, defeatType);
    GameCore::Reporting::Event::Send(
        0x81a4085d,
        static_cast<int>(defeatedPlayer), static_cast<int>(defeatType));
    if (bShowDefeatDiplo) {
        const GameCore::PlayerTypes localPlayer = GameCore::Context::Globals::GetLocalPlayer();
        GameCore::Diplomacy::Manager::RequestSession(
            defeatedPlayer, localPlayer,
            static_cast<GameCore::Diplomacy::Statement::Types::Type>(0x07ad627c), nullptr);
    }
}

// Linux XP2 RVA 0x2a337a0
bool VictoryManager::SetWinningTeam(GameCore::TeamTypes team,
                                    GameCore::VictoryTypes victoryType) {
    if (team == static_cast<GameCore::TeamTypes>(-1)
        || victoryType == static_cast<GameCore::VictoryTypes>(-1)
        || m_WinningTeam != static_cast<GameCore::TeamTypes>(-1)) {
        return false;
    }
    HandleTeamVictory(team, victoryType);
    return true;
}

// Linux XP2 RVA 0x2a33790
GameCore::TeamTypes VictoryManager::GetWinningTeam() const { return m_WinningTeam; }

// Linux XP2 RVA 0x2a337c0
void VictoryManager::HandleTeamVictory(GameCore::TeamTypes team,
                                       GameCore::VictoryTypes victoryType) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victories = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * definition =
        victories.At(static_cast<unsigned int>(victoryType));
    if (!definition) {
        return;
    }

    const GameCore::VictoryTypes victory_index =
        static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
    if (definition->IsRequiresMultipleTeams()) {
        GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
        const GameCore::Player::List & aliveMajors = kPlayerManager.GetAliveMajors();
        std::vector<GameCore::TeamTypes> teams;
        teams.reserve(aliveMajors.size());
        for (GameCore::Player::Instance * pkOtherPlayer : aliveMajors) {
            teams.emplace_back(pkOtherPlayer->GetTeam());
        }
        ASL::StdLib::Sort::sort(teams.begin(), teams.end());
        teams.erase(std::unique(teams.begin(), teams.end()), teams.end());
        if (teams.size() <= 1) {
            return;
        }
    }

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        int current = 0;
        int total = 0;
        if (!victory.RequirementSet->GetProgress(current, total)) {
            current = 0;
            total = 0;
        }
        m_VictoryProgress.emplace_back(victory.TeamId, victory.VictoryType,
                                      current, total);
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();

    m_WinningTeam = team;
    m_WinningVictoryType = victory_index;
    GameCore::Context::Globals::GetGame()->GetSignals().TeamVictorious.Dispatch(
        GetWinningTeam(), victory_index);
    GameCore::Reporting::Event::Send(
        0x1c79a5d4,
        static_cast<int>(GetWinningTeam()), static_cast<int>(victory_index));
}

// Linux XP2 RVA 0x2a33ad0
GameEffects::RequirementSetReference VictoryManager::GetDefeatRequirements(
    GameCore::DefeatTypes defeat, GameCore::PlayerTypes player) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        definitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * const definition =
        definitions.Find(static_cast<unsigned int>(defeat));
    if (definition) {
        const GameCore::DefeatTypes defeat_index =
            static_cast<GameCore::DefeatTypes>(definition->GetCollectionIndex());
        const auto it = std::find_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
            // Linux XP2 RVA 0x2a34690
            [player, defeat_index](const DefeatRequirement & entry) {
                return entry.PlayerId == player && entry.DefeatType == defeat_index;
            });
        if (it != m_DefeatRequirements.end()) {
            return it->RequirementSet;
        }
    }
    return GameEffects::RequirementSetReference();
}

// Linux XP2 RVA 0x2a33b80
GameEffects::RequirementSetReference VictoryManager::GetVictoryRequirements(
    GameCore::VictoryTypes victory, GameCore::TeamTypes team) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(victory));
    if (definition) {
        const GameCore::VictoryTypes victory_index =
            static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
        const auto it = std::find_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a346b0
            [team, victory_index](const VictoryRequirement & entry) {
                return entry.TeamId == team && entry.VictoryType == victory_index;
            });
        if (it != m_VictoryRequirements.end()) {
            return it->RequirementSet;
        }
    }
    return GameEffects::RequirementSetReference();
}

// Linux XP2 RVA 0x2a33c40
bool VictoryManager::GetVictoryProgress(GameCore::TeamTypes eTeam,
                                        GameCore::VictoryTypes eVictory,
                                        int & current, int & total) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(eVictory));
    if (definition) {
        const GameCore::VictoryTypes victory_index =
            static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
        for (const VictoryRequirement & victory : m_VictoryRequirements) {
            if (victory.TeamId == eTeam && victory.VictoryType == victory_index) {
                if (!victory.RequirementSet->GetProgress(current, total)) {
                    current = 0;
                    total = 0;
                }
                return true;
            }
        }
        for (const auto & cache : m_VictoryProgress) {
            if (std::get<0>(cache) == eTeam && std::get<1>(cache) == victory_index) {
                current = std::get<2>(cache);
                total = std::get<3>(cache);
                return true;
            }
        }
    }
    current = 0;
    total = 0;
    return false;
}

// Linux XP2 RVA 0x2a33e00
void VictoryManager::HandleGlobalDefeat(GameCore::DefeatTypes defeatType) {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (VictoryRequirement & victory : m_VictoryRequirements) {
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();

    const GameCore::Player::List & aliveMajors = kPlayerManager.GetAliveMajors();
    GameCore::Player::List livingPlayers(aliveMajors);
    for (GameCore::Player::Instance * player : livingPlayers) {
        HandlePlayerDefeat(player->GetID(), defeatType);
    }
}

// Linux XP2 RVA 0x2a340b0
void VictoryManager::Fill(GameCore::Game::VictoryProgressVector & kProgress) const {
    kProgress.clear();

    const GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::TeamMap & kTeams = kPlayerManager.GetTeamPlayersMap();
    for (auto kTeamItr = kTeams.begin(); kTeamItr != kTeams.end(); ++kTeamItr) {
        GameCore::TeamTypes eTeam = (*kTeamItr).first;
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
            victories = GameCore::Definitions::GetVictoryDefinitions();
        for (GameCore::Definition::Victory * def : victories) {
            if (!def) {
                continue;
            }
            GameCore::VictoryTypes eVictoryType =
                static_cast<GameCore::VictoryTypes>(def->GetCollectionIndex());
            for (const VictoryRequirement & victory : m_VictoryRequirements) {
                if (victory.TeamId == eTeam && victory.VictoryType == eVictoryType) {
                    int current;
                    int total;
                    if (!victory.RequirementSet->GetProgress(current, total)) {
                        current = 0;
                        total = 0;
                    }
                    kProgress.emplace_back(eTeam, eVictoryType, current, total);
                    break;
                }
            }
        }
    }
}

VictoryManager::~VictoryManager() = default;
}

namespace GameCore::Game {

GameCore::VictoryTypes VictoryManager::GetWinningVictoryType() const {
    return m_WinningVictoryType;
}

// Linux XP2 RVA 0x2a31db0
bool VictoryManager::IsInitialized() const { return m_Initialized; }

} // namespace GameCore::Game
