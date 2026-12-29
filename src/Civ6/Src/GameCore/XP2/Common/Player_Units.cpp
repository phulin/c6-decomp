#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/src/GameCore/Utilities/WeightedVectorLifetime.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include <algorithm>
#include <cstring>
#include <utility>
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/Trait.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommand.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplace.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace Serialization {

static const int CurrentVersion = 22;

// Linux XP2 RVA 0x2ba1a80
OStream& operator<<(OStream& stream, const GameCore::Player::Units& value) {
    stream << CurrentVersion;
    stream << value.m_kUnits;
    WriteIndexHashArray(stream, value.m_aCurrentUnitCost.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_axUnitProductionMultiplier.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraUnitCopy.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiEnableWallAttackWholeGamePromotionClass.get().data(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    WriteIndexHashArray(stream, value.m_bUnitBuildDisabled.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_bNoSettlingCities;
    stream << value.m_bNoForeignHeal;
    stream << value.m_bNoNeutralHeal;
    Serialization::operator<<(stream, value.m_aiAddOnDistrictFounding.get());

    const auto& freePass = value.m_aUnitFreePass.get();
    const int freePassCount = static_cast<int>(freePass.size());
    stream << freePassCount;
    auto unit = freePass.begin();
    const auto end = freePass.end();
    for (; unit != end; ++unit) {
        WriteIndexToHash(stream, static_cast<uint>(*unit),
                         GameCore::Definitions::GetUnitDefinitions());
    }

    stream << value.m_aUnitEmbarkationPass;
    stream << value.m_iExtraBuildCharges;
    WriteIndexHashArray(stream, value.m_aiExtraBuildCharges.get().data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_iExtraSpreadCharges;
    stream << value.m_iEmbarkedMovementModifier;
    stream << value.m_iUpgradeMilitaryFormationOnCityConquestCount;
    stream << value.m_PromotionSelections;
    stream << value.m_ProposedPromotions;
    stream << value.m_BasePromotions;
    stream << value.m_kUnlimitedPromotionChoiceUnitTypes;

    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandCorpsUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandArmyUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalCorpsUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalArmyUnlockCivic.get()),
                     GameCore::Definitions::GetCivicDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandCorpsUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eLandArmyUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalCorpsUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<uint>(value.m_eNavalArmyUnlockTech.get()),
                     GameCore::Definitions::GetTechnologyDefinitions());

    stream << value.m_uiPeakUnits;
    stream << value.m_iLandCorpsModifiedStrength;
    stream << value.m_iLandArmyModifiedStrength;
    stream << value.m_iNavalCorpsModifiedStrength;
    stream << value.m_iNavalArmyModifiedStrength;
    stream << value.m_iEnableWallAttackWholeGame;
    stream << value.m_iRockBandAlbumSalesModifier;
    stream << value.m_eBannedProductionYield;
    stream << value.m_eFavoredProductionYield;
    stream << value.m_xFavoredProductionModifier;
    stream << value.m_xUpgradeCostModifier;
    WriteIndexHashArray(stream, &value.m_aiCurrentUnitResourceCost.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, &value.m_aiUnitFuelDemands.get().front(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2ba1e60
IStream& operator>>(IStream& stream, GameCore::Player::Units& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_kUnits;

    ReadIndexHashArray(stream, value.m_aCurrentUnitCost.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, value.m_axUnitProductionMultiplier.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadIndexHashArray(stream, value.m_aiExtraUnitCopy.edit().data(),
                       GameCore::Definitions::GetUnitDefinitions());

    if (iVersion <= 18) {
        ReadVersioned(stream, value.m_aiEnableWallAttackWholeGamePromotionClass,
                      iVersion, 16, value.m_aiEnableWallAttackWholeGamePromotionClass);
    } else {
        ReadIndexHashArrayVersioned(stream,
                                    value.m_aiEnableWallAttackWholeGamePromotionClass.edit().data(),
                                    GameCore::Definitions::GetUnitPromotionClassDefinitions(),
                                    iVersion, 19, 0);
    }
    ReadIndexHashArrayVersioned(stream, value.m_bUnitBuildDisabled.edit().data(),
                                GameCore::Definitions::GetUnitDefinitions(), iVersion, 10, false);
    ReadVersioned(stream, value.m_bNoSettlingCities, iVersion, 10, false);
    ReadVersioned(stream, value.m_bNoForeignHeal, iVersion, 11, false);
    ReadVersioned(stream, value.m_bNoNeutralHeal, iVersion, 11, false);

    if (iVersion >= 7) {
        stream >> value.m_aiAddOnDistrictFounding;
    } else {
        const auto& units = GameCore::Definitions::GetUnitDefinitions();
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > dummyVector;
        dummyVector.resize(units.GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, dummyVector.data(),
                                    GameCore::Definitions::GetUnitDefinitions(),
                                    iVersion, 5, 0);
    }

    if (iVersion == 3) {
        int iFreePassSize;
        stream >> iFreePassSize;
        value.m_aUnitFreePass.edit().resize(iFreePassSize);
        ReadArray(stream, &value.m_aUnitFreePass.edit().front(), iFreePassSize);
    } else if (iVersion >= 4) {
        int iFreePassSize;
        stream >> iFreePassSize;
        value.m_aUnitFreePass.edit().resize(iFreePassSize);
        for (int i = 0; i < iFreePassSize; ++i) {
            value.m_aUnitFreePass.edit()[i] = static_cast<GameCore::UnitTypes>(
                ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
        }
    }

    ReadVersioned(stream, value.m_aUnitEmbarkationPass.edit(), iVersion, 22,
                  value.m_aUnitEmbarkationPass.get());
    stream >> value.m_iExtraBuildCharges;
    if (iVersion >= 21) {
        ReadIndexHashArray(stream, value.m_aiExtraBuildCharges.edit().data(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else if (value.m_iExtraBuildCharges.get() > 0) {
        const uint UNIT_BUILDER_HASH = 0x11d57532;
        const GameCore::UnitTypes eBuilderTypeIndex = GameCore::Types::GetIndex(
            static_cast<GameCore::UnitTypes>(UNIT_BUILDER_HASH));
        if (eBuilderTypeIndex != static_cast<GameCore::UnitTypes>(-1)) {
            value.ChangeExtraBuildCharges(eBuilderTypeIndex, value.m_iExtraBuildCharges.get());
        }
    }

    stream >> value.m_iExtraSpreadCharges;
    ReadVersioned(stream, value.m_iEmbarkedMovementModifier, iVersion, 6, 0);
    ReadVersioned(stream, value.m_iUpgradeMilitaryFormationOnCityConquestCount,
                  iVersion, 12, 0);
    stream >> value.m_PromotionSelections;
    stream >> value.m_ProposedPromotions;
    ReadVersioned(stream, value.m_BasePromotions, iVersion, 20, value.m_BasePromotions);

    if (iVersion >= 2) {
        stream >> value.m_kUnlimitedPromotionChoiceUnitTypes;
    }
    if (iVersion <= 3) {
        ReadVersioned(stream, value.m_eLandCorpsUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eLandArmyUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eNavalCorpsUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eNavalArmyUnlockCivic, iVersion, 3,
                      static_cast<GameCore::CivicTypes>(-1));
        ReadVersioned(stream, value.m_eLandCorpsUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eLandArmyUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eNavalCorpsUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
        ReadVersioned(stream, value.m_eNavalArmyUnlockTech, iVersion, 3,
                      static_cast<GameCore::TechTypes>(-1));
    }

    value.m_eLandCorpsUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandArmyUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalCorpsUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalArmyUnlockCivic = static_cast<GameCore::CivicTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetCivicDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandCorpsUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eLandArmyUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalCorpsUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));
    value.m_eNavalArmyUnlockTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTechnologyDefinitions(),
                                 iVersion, 4, -1));

    ReadVersioned(stream, value.m_uiPeakUnits, iVersion, 9, value.m_kUnits.Size());
    if (iVersion >= 8) {
        stream >> value.m_iLandCorpsModifiedStrength;
        stream >> value.m_iLandArmyModifiedStrength;
        stream >> value.m_iNavalCorpsModifiedStrength;
        stream >> value.m_iNavalArmyModifiedStrength;
    }
    ReadVersioned(stream, value.m_iEnableWallAttackWholeGame, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iRockBandAlbumSalesModifier, iVersion, 18, 0);
    ReadVersioned(stream, value.m_eBannedProductionYield, iVersion, 15,
                  static_cast<GameCore::YieldTypes>(-1));
    ReadVersioned(stream, value.m_eFavoredProductionYield, iVersion, 15,
                  static_cast<GameCore::YieldTypes>(-1));
    ReadVersioned(stream, value.m_xFavoredProductionModifier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_xUpgradeCostModifier, iVersion, 17, 0);

    if (iVersion >= 14) {
        ReadIndexHashArray(stream, value.m_aiCurrentUnitResourceCost.edit().data(),
                           GameCore::Definitions::GetUnitDefinitions());
    } else {
        const auto& definitions = GameCore::Definitions::GetUnitDefinitions();
        for (const auto& unitDef : definitions) {
            if (unitDef->GetStrategicResource()) {
                const auto* pUnitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(
                    unitDef->GetTypeHash());
                if (pUnitXP2) {
                    const int iBaseCost = pUnitXP2->GetResourceCost();
                    const int iResourceCost =
                        GameCore::Rules::Economic::Get().AdjustForGameSpeed(iBaseCost);
                    value.m_aiCurrentUnitResourceCost.edit()[unitDef->GetCollectionIndex()] =
                        iResourceCost;
                }
            }
        }
    }
    ReadIndexHashArrayVersioned(stream, value.m_aiUnitFuelDemands.edit().data(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 18, 0);
    value.SetCanEverTrain();

    auto it = value.m_kUnits.begin();
    while (it != value.m_kUnits.end()) {
        const auto* definition = it->GetDefinition();
        if (definition) {
            it++;
        } else {
            it = value.m_kUnits.Remove(it);
        }
    }
    return stream;
}

// Linux XP2 RVA 0x2ba18e0
OStream& operator<<(OStream& stream, const GameCore::Player::RandomPromotionSelection& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1920
IStream& operator>>(IStream& stream, GameCore::Player::RandomPromotionSelection& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1960
OStream& operator<<(OStream& stream, const GameCore::Player::ProposedPromotion& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19a0
IStream& operator>>(IStream& stream, GameCore::Player::ProposedPromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19e0
OStream& operator<<(OStream& stream, const GameCore::Player::BasePromotion& value) {
    stream << CurrentVersion;
    stream << value.m_eUnit;
    stream << value.m_ePromotion;
    stream << value.m_iCount;
    return stream;
}

// Linux XP2 RVA 0x2ba1a30
IStream& operator>>(IStream& stream, GameCore::Player::BasePromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnit;
    stream >> value.m_ePromotion;
    stream >> value.m_iCount;
    return stream;
}

} // namespace Serialization

namespace Platform { int strcmp(const char*, const char*); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba2f90
Units::Units()
    : m_syncArchive(*this, AutoVariableString("Player::Units"), AutoVariable::GetSyncManager()),
      m_pkParent(),
      m_kUnits(),
      m_uiPeakUnits(0),
      m_kUnlimitedPromotionChoiceUnitTypes(AutoVariableString("m_kUnlimitedPromotionChoiceUnitTypes"), m_syncArchive),
      m_unitBuildMap(AutoVariableString("m_unitBuildMap"), m_syncArchive),
      m_bNoSettlingCities(AutoVariableString("m_bNoSettlingCities"), m_syncArchive),
      m_bNoForeignHeal(AutoVariableString("m_bNoForeignHeal"), m_syncArchive),
      m_bNoNeutralHeal(AutoVariableString("m_bNoNeutralHeal"), m_syncArchive),
      m_bUnitBuildDisabled(AutoVariableString("m_bUnitBuildDisabled"), m_syncArchive),
      m_aCurrentUnitCost(AutoVariableString("m_aCurrentUnitCost"), m_syncArchive),
      m_aiCurrentUnitResourceCost(AutoVariableString("m_aiCurrentUnitResourceCost"), m_syncArchive),
      m_axUnitProductionMultiplier(AutoVariableString("m_axUnitProductionMultiplier"), m_syncArchive),
      m_aiExtraUnitCopy(AutoVariableString("m_aiExtraUnitCopy"), m_syncArchive),
      m_aiEnableWallAttackWholeGamePromotionClass(
          AutoVariableString("m_aiEnableWallAttackWholeGamePromotionClass"), m_syncArchive),
      m_aUnitFreePass(AutoVariableString("m_aUnitFreePass"), m_syncArchive),
      m_aUnitEmbarkationPass(AutoVariableString("m_aUnitEmbarkationPass"), m_syncArchive),
      m_aiAddOnDistrictFounding(AutoVariableString("m_aiAddOnDistrictFounding"), m_syncArchive),
      m_iExtraBuildCharges(AutoVariableString("m_iExtraBuildCharges"), m_syncArchive, 0, false),
      m_aiExtraBuildCharges(AutoVariableString("m_aiExtraBuildCharges"), m_syncArchive),
      m_iExtraSpreadCharges(AutoVariableString("m_iExtraSpreadCharges"), m_syncArchive, 0, false),
      m_iEmbarkedMovementModifier(AutoVariableString("m_iEmbarkedMovementModifier"), m_syncArchive, 0, false),
      m_iUpgradeMilitaryFormationOnCityConquestCount(
          AutoVariableString("m_iUpgradeMilitaryFormationOnCityConquestCount"), m_syncArchive, 0, false),
      m_PromotionSelections(AutoVariableString("m_PromotionSelections"), m_syncArchive),
      m_ProposedPromotions(AutoVariableString("m_ProposedPromotions"), m_syncArchive),
      m_BasePromotions(AutoVariableString("m_BasePromotions"), m_syncArchive),
      m_eLandCorpsUnlockCivic(AutoVariableString("m_eLandCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandArmyUnlockCivic(AutoVariableString("m_eLandArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalCorpsUnlockCivic(AutoVariableString("m_eNavalCorpsUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eNavalArmyUnlockCivic(AutoVariableString("m_eNavalArmyUnlockCivic"), m_syncArchive, CivicTypes(-1), false),
      m_eLandCorpsUnlockTech(AutoVariableString("m_eLandCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eLandArmyUnlockTech(AutoVariableString("m_eLandArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalCorpsUnlockTech(AutoVariableString("m_eNavalCorpsUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_eNavalArmyUnlockTech(AutoVariableString("m_eNavalArmyUnlockTech"), m_syncArchive, TechTypes(-1), false),
      m_iLandCorpsModifiedStrength(AutoVariableString("m_iLandCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iLandArmyModifiedStrength(AutoVariableString("m_iLandArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalCorpsModifiedStrength(AutoVariableString("m_iNavalCorpsModifiedStrength"), m_syncArchive, 0, false),
      m_iNavalArmyModifiedStrength(AutoVariableString("m_iNavalArmyModifiedStrength"), m_syncArchive, 0, false),
      m_iEnableWallAttackWholeGame(AutoVariableString("m_iEnableWallAttackWholeGame"), m_syncArchive, 0, false),
      m_iRockBandAlbumSalesModifier(AutoVariableString("m_iRockBandAlbumSalesModifier"), m_syncArchive, 0, false),
      m_eBannedProductionYield(AutoVariableString("m_eBannedProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_eFavoredProductionYield(AutoVariableString("m_eFavoredProductionYield"), m_syncArchive, YieldTypes(-1), false),
      m_xFavoredProductionModifier(AutoVariableString("m_xFavoredProductionModifier"), m_syncArchive, FixedPoint(0), false),
      m_xUpgradeCostModifier(AutoVariableString("m_xUpgradeCostModifier"), m_syncArchive, FixedPoint(0), false),
      m_aiUnitFuelDemands(AutoVariableString("m_aiUnitFuelDemands"), m_syncArchive) {}

// Linux XP2 RVA 0x2ba40d0
Units::~Units() {
    Uninitialize();
}

// Linux XP2 RVA 0x2ba5960
int Units::GetCost(UnitTypes eUnit) const {
    return m_aCurrentUnitCost.get()[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2ba5680
int Units::GetNumUnitsOfType(UnitTypes eUnit) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnit) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba6230
void Units::AddUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (!UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        m_kUnlimitedPromotionChoiceUnitTypes.edit().push_back(eUnit);
    }
}

// Linux XP2 RVA 0x2ba62e0
void Units::RemoveUnlimitedPromotionChoiceUnitType(UnitTypes eUnit) {
    if (UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
        auto removed = eastl::remove(types.edit().begin(), types.edit().end(), eUnit);
        types.edit().erase(removed, types.edit().end());
    }
}

// Linux XP2 RVA 0x2ba6680
bool Units::IsProposedPromotion(IDType iUnitID, UnitPromotionTypes ePromotion) const {
    const auto& promotions = m_ProposedPromotions.get();
    const auto found = eastl::find_if(promotions.begin(), promotions.end(),
        [&ePromotion, &iUnitID](const ProposedPromotion& row) {
            return row.m_ePromotion == ePromotion && row.m_iUnitID == iUnitID;
        });
    return found != promotions.end();
}

// Linux XP2 RVA 0x2ba68a0
void Units::SwapProposedPromotionUnitID(IDType iOldID, IDType iNewID) {
    for (auto& row : m_ProposedPromotions.edit()) {
        if (row.m_iUnitID == iOldID) row.m_iUnitID = iNewID;
    }
}

// Linux XP2 RVA 0x2ba6900
bool Units::HasProposedPromotions(IDType iID) const {
    for (const auto& row : m_ProposedPromotions.get()) {
        if (row.m_iUnitID == iID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6bf0
void Units::ChangeAddOnDistrictFounding(uint32 districtHash, uint32 unitHash, int iDelta) {
    m_aiAddOnDistrictFounding.edit()[districtHash][unitHash] += iDelta;
}

// Linux XP2 RVA 0x2ba6fd0
void Units::AssignBasePromotionsToUnits() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const auto type = it->GetType();
        for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
            const auto entry = m_BasePromotions.edit()[i];
            if (entry.m_eUnit == type && entry.m_iCount > 0 &&
                !it->GetExperience().HasPromotion(entry.m_ePromotion)) {
                it->EditExperience().SetPromotion(entry.m_ePromotion);
            }
        }
    }
}

// Linux XP2 RVA 0x2ba71d0
void Units::AssignBasePromotions(Unit::Instance* pkUnit) {
    if (!pkUnit) return;
    const auto type = pkUnit->GetType();
    for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
        const auto entry = m_BasePromotions.edit()[i];
        if (entry.m_eUnit == type && entry.m_iCount > 0 &&
            !pkUnit->GetExperience().HasPromotion(entry.m_ePromotion)) {
            pkUnit->EditExperience().SetPromotion(entry.m_ePromotion);
        }
    }
}

// Linux XP2 RVA 0x2ba6270
bool Units::UnitTypeReceievesUnlimitedPromotionChoices(UnitTypes eUnit) {
    auto& types = m_kUnlimitedPromotionChoiceUnitTypes;
    auto found = eastl::find(types.edit().begin(), types.edit().end(), eUnit);
    return found != types.edit().end();
}

// Linux XP2 RVA 0x2ba6950
CivicTypes Units::GetCorpsArmyUnlockCivic(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockCivic.get();
        return m_eLandArmyUnlockCivic.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockCivic.get();
    return m_eNavalArmyUnlockCivic.get();
}

// Linux XP2 RVA 0x2ba6990
void Units::SetCorpsArmyUnlockCivic(bool bLand, bool bCorps, CivicTypes eCivic) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockCivic = eCivic;
        else m_eLandArmyUnlockCivic = eCivic;
    } else if (bCorps) {
        m_eNavalCorpsUnlockCivic = eCivic;
    } else {
        m_eNavalArmyUnlockCivic = eCivic;
    }
}

// Linux XP2 RVA 0x2ba69d0
TechTypes Units::GetCorpsArmyUnlockTech(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_eLandCorpsUnlockTech.get();
        return m_eLandArmyUnlockTech.get();
    }
    if (bCorps) return m_eNavalCorpsUnlockTech.get();
    return m_eNavalArmyUnlockTech.get();
}

// Linux XP2 RVA 0x2ba6a10
void Units::SetCorpsArmyUnlockTech(bool bLand, bool bCorps, TechTypes eTech) {
    if (bLand) {
        if (bCorps) m_eLandCorpsUnlockTech = eTech;
        else m_eLandArmyUnlockTech = eTech;
    } else if (bCorps) {
        m_eNavalCorpsUnlockTech = eTech;
    } else {
        m_eNavalArmyUnlockTech = eTech;
    }
}

// Linux XP2 RVA 0x2ba6a50
void Units::SetModifiedArmyCorpsStrength(bool bLand, bool bCorps, int iAmount) {
    if (bLand) {
        if (bCorps) {
            m_iLandCorpsModifiedStrength = static_cast<int>(
                static_cast<uint>(m_iLandCorpsModifiedStrength.get()) + static_cast<uint>(iAmount));
        } else {
            m_iLandArmyModifiedStrength = static_cast<int>(
                static_cast<uint>(m_iLandArmyModifiedStrength.get()) + static_cast<uint>(iAmount));
        }
    } else if (bCorps) {
        m_iNavalCorpsModifiedStrength = static_cast<int>(
            static_cast<uint>(m_iNavalCorpsModifiedStrength.get()) + static_cast<uint>(iAmount));
    } else {
        m_iNavalArmyModifiedStrength = static_cast<int>(
            static_cast<uint>(m_iNavalArmyModifiedStrength.get()) + static_cast<uint>(iAmount));
    }
}

// Linux XP2 RVA 0x2ba6ab0
int Units::GetModifiedArmyCorpsStrength(bool bLand, bool bCorps) const {
    if (bLand) {
        if (bCorps) return m_iLandCorpsModifiedStrength.get();
        return m_iLandArmyModifiedStrength.get();
    }
    if (bCorps) return m_iNavalCorpsModifiedStrength.get();
    return m_iNavalArmyModifiedStrength.get();
}

// Linux XP2 RVA 0x2ba54a0
Unit::Instance * Units::CreateAt(IDType listID) {
    return m_kUnits.AddAt(listID);
}

// Linux XP2 RVA 0x2ba5c00
void Units::RecomputeAllCosts() {
    for (const auto& unit : Definitions::GetUnitDefinitions()) {
        RecomputeCost(UnitTypes(unit->GetCollectionIndex()));
        RecomputeResourceCost(UnitTypes(unit->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x2ba5b10
int Units::GetResourceCost(UnitTypes eUnit, MilitaryFormationTypes eMilitaryFormation) const {
    const int index = static_cast<int>(eUnit);
    uint cost = m_aiCurrentUnitResourceCost.get()[index];
    if (Definitions::GetUnitDefinitions().At(index)) {
        if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) cost *= 2;
        if (eMilitaryFormation == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) cost *= 3;
    }
    return static_cast<int>(cost);
}

// Linux XP2 RVA 0x2ba6160
int Units::GetNumUnitsFromCity(UnitTypes eUnitType, IDType cityID) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if (it->GetType() == eUnitType && cityID == it->GetArchaeology().GetHomeCityID()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba5450
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters,
                              int iX, int iY, const Unit::Placement::Parameters*) {
    auto* unit = Create(parameters);
    if (unit && !Unit::Placement::Set(unit, iX, iY, 1, 0)) {
        Destroy(unit);
        unit = nullptr;
    }
    return unit;
}

// Linux XP2 RVA 0x2ba4f30
Unit::Instance* Units::Create(const Unit::InitializationParameters& parameters) {
    const auto* const unitReference =
        Definitions::GetUnitDefinitions().Find(parameters.m_eUnitTypeHash);
    if (!unitReference) return nullptr;

    Unit::Instance* unit = nullptr;
    IDType id = IDType(-1);
    if (parameters.m_uiID != IDType(-1)) {
        if (!m_kUnits.Find(parameters.m_uiID)) {
            unit = m_kUnits.AddAt(parameters.m_uiID);
            id = parameters.m_uiID;
        }
    } else {
        id = m_kUnits.Add(&unit);
    }

    if (unit) {
        PlayerTypes owner = m_pkParent->GetID();
        unit->m_id = id;
        unit->m_eOwner = owner;
        unit->m_eOriginalOwner = owner;
        unit->m_syncArchive.SetID(unit->GetComponentID().GetBits());

        if (!unit->Initialize(parameters, m_pkParent->IsScratch())) {
            m_kUnits.Remove(id);
            unit = nullptr;
        }
        if (unit) {
            m_uiPeakUnits = Platform::Max(m_uiPeakUnits, m_kUnits.Size());

            if (parameters.m_uiFormationID != static_cast<uint>(-1)) {
                auto* formation = m_pkParent->GetFormations().Find(parameters.m_uiFormationID);
                if (formation) formation->AddUnit(unit->GetID());
            }
            if (!unit->m_pkFormation) m_pkParent->EditFormations().Create(unit->GetID());
            if (unit->EditFormation()) unit->EditFormation()->RestoreMovement();

            if (!parameters.m_bDoNotName) {
                const auto& units = Definitions::GetUnitDefinitions();
                if ((units.At(static_cast<uint>(unit->GetType()))->IsSpy() ||
                     units.At(static_cast<uint>(unit->GetType()))->IsExtractsArtifacts()) &&
                    !m_pkParent->IsScratch()) {
                    auto random = fastdelegate::MakeDelegate(
                        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                    unit->EditExperience().SetVeteranName(Unit::Experience::NameString(
                        m_pkParent->EditNameManager().GetNextCitizenName(
                            &random, static_cast<DiplomaticSourceTypes>(0))));
                }
            }
        }
    }

    auto* game = Context::Globals::GetGame();
    auto& createdSignal = game->GetSignals().OnUnitCreated;
    const auto* city = City::CManager::GetCity(parameters.m_CityID);
    createdSignal.Dispatch(unit, city);
    m_pkParent->GetSignals().OnUnitCreated.Dispatch(unit);
    return unit;
}

// Linux XP2 RVA 0x2ba5310
void Units::Destroy(Unit::Instance* unit) {
    if (!unit) return;

    if (!unit->IsDelayedDeath()) {
        unit->m_bDelayedDeath = true;
        Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);
    }

    const IDType unitID = unit->GetID();
    Unit::Placement::Remove(unit);
    auto* formation = unit->EditFormation();
    if (formation) {
        formation->RemoveUnit(unitID);
        if (formation->GetUnitCount() == 0) {
            m_pkParent->EditFormations().Destroy(formation);
        }
    }

    if (m_pkParent->IsHuman()) {
        auto* notification = static_cast<Reporting::Notification::PromoteUnit*>(
            Reporting::Notification::Manager::Edit().FindType(
                Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE, unit->GetOwner()));
        if (notification) {
            UnitID componentID = unit->GetComponentID();
            notification->RemovePromotableUnit(componentID);
        }
    }
    m_kUnits.Remove(unitID);
}

// Linux XP2 RVA 0x2ba54b0
void Units::DelayedDestroy(Unit::Instance* unit) {
    if (!unit || unit->m_bDelayedDeath.get()) return;

    unit->m_bDelayedDeath = true;
    Context::Globals::GetGame()->GetSignals().OnUnitDestroyed.Dispatch(unit);

    auto* formation = unit->EditFormation();
    if (formation && formation->GetUnitCount() > 1) {
        formation->RemoveUnit(unit->GetID());
        m_pkParent->EditFormations().Create(unit->GetID());
    }
    (void)unit->GetID();
    Unit::Placement::Remove(unit);
}

// Linux XP2 RVA 0x2ba4510
void Units::Uninitialize() {
    m_syncArchive.SetID(static_cast<uint>(-1));
    m_kUnits.Clear();
    m_aCurrentUnitCost.edit().clear();
    m_axUnitProductionMultiplier.edit().clear();
    m_aiExtraUnitCopy.edit().clear();
    m_aiExtraBuildCharges.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().clear();
    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiCurrentUnitResourceCost.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_aiUnitFuelDemands.edit().clear();
    m_BasePromotions.edit().clear();
}

// Linux XP2 RVA 0x2ba4620
void Units::Reset() {
    m_kUnits.Clear();
    SetCanEverTrain();

    const auto& units = Definitions::GetUnitDefinitions();
    const auto& unitPromotions = Definitions::GetUnitPromotionDefinitions();
    const auto& unitCommands = Definitions::GetUnitCommandDefinitions();
    const auto& promotionClasses = Definitions::GetUnitPromotionClassDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_bUnitBuildDisabled.edit().clear();
    m_bUnitBuildDisabled.edit().resize(units.GetCount(), false);
    m_bNoSettlingCities = false;
    m_bNoForeignHeal = false;
    m_bNoNeutralHeal = false;
    m_kUnlimitedPromotionChoiceUnitTypes.edit().clear();

    m_aCurrentUnitCost.edit().clear();
    m_aCurrentUnitCost.edit().resize(units.GetCount(), 0);
    m_aiCurrentUnitResourceCost.edit().clear();
    m_aiCurrentUnitResourceCost.edit().resize(units.GetCount(), 0);
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);
    m_axUnitProductionMultiplier.edit().resize(units.GetCount(), FixedPoint(1));
    m_aiExtraUnitCopy.edit().resize(units.GetCount(), 0);
    m_aiExtraBuildCharges.edit().resize(units.GetCount(), 0);

    m_aUnitFreePass.edit().clear();
    m_aUnitEmbarkationPass.edit().clear();
    m_aiEnableWallAttackWholeGamePromotionClass.edit().resize(promotionClasses.GetCount(), 0);
    m_aUnitFreePass.edit().clear();
    m_aiAddOnDistrictFounding.edit().clear();
    m_PromotionSelections.edit().clear();
    m_ProposedPromotions.edit().clear();
    m_BasePromotions.edit().clear();

    m_iExtraBuildCharges = 0;
    m_iExtraSpreadCharges = 0;
    m_iEmbarkedMovementModifier = 0;
    m_iUpgradeMilitaryFormationOnCityConquestCount = 0;
    m_uiPeakUnits = 0;

    const auto* corpsCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_CORPS"));
    if (corpsCommand) {
        if (const auto* civic = corpsCommand->GetPrereqCivicReference()) {
            m_eLandCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalCorpsUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = corpsCommand->GetPrereqTechReference()) {
            m_eLandCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalCorpsUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }
    const auto* armyCommand = unitCommands.Find(Utilities::MakeHash("UNITCOMMAND_FORM_ARMY"));
    if (armyCommand) {
        if (const auto* civic = armyCommand->GetPrereqCivicReference()) {
            m_eLandArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
            m_eNavalArmyUnlockCivic = CivicTypes(civic->GetCollectionIndex());
        }
        if (const auto* tech = armyCommand->GetPrereqTechReference()) {
            m_eLandArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
            m_eNavalArmyUnlockTech = TechTypes(tech->GetCollectionIndex());
        }
    }

    m_iLandCorpsModifiedStrength = 0;
    m_iNavalCorpsModifiedStrength = 0;
    m_iLandArmyModifiedStrength = 0;
    m_iNavalArmyModifiedStrength = 0;
    m_iEnableWallAttackWholeGame = 0;
    m_eBannedProductionYield = YieldTypes(-1);
    m_eFavoredProductionYield = YieldTypes(-1);
    m_xFavoredProductionModifier = FixedPoint(0);
    m_xUpgradeCostModifier = FixedPoint(0);

    for (auto* const& unit : units) {
        UnitTypes index = static_cast<UnitTypes>(unit->GetCollectionIndex());

        FixedPoint startingCostMultiplier(1);
        const auto* configuration = Context::Globals::GetConfiguration();
        const EraTypes startEra = Types::GetIndex(configuration->GetStartEra());
        if (startEra != EraTypes::NO_ERA) {
            FixedPoint productionRate(
                GameCore::Player::Initializer::GetProductionRate(*configuration));
            startingCostMultiplier = (FixedPoint(100) - productionRate) / FixedPoint(100);
        }
        int cost = Rules::Economic::Get().AdjustForGameSpeed(unit->GetCost());
        m_aCurrentUnitCost.edit()[static_cast<int>(index)] = (FixedPoint(cost) * startingCostMultiplier).AsInt();

        if (unit->GetNumRandomChoices() > 0) {
            for (auto* const& it : unitPromotions) {
                if (std::strcmp(it->GetPromotionClass(), unit->GetPromotionClass()) == 0) {
                    RandomPromotionSelection selection;
                    selection.m_ePromotion = UnitPromotionTypes(it->GetCollectionIndex());
                    selection.m_iTimesSelected = 0;
                    m_PromotionSelections.edit().push_back(selection);
                }
            }
        }
    }
    InitializeResourceCosts();
}

// Linux XP2 RVA 0x2ba4e90
void Units::Initialize(GameCore::Player::Instance* pkParent) {
    m_pkParent = pkParent;
    if (pkParent->IsParticipant()) {
        ComponentID componentID(m_pkParent->GetID(), 0, ComponentID::PLAYER_UNITS);
        m_syncArchive.SetID(componentID.GetBits());
    } else {
        m_syncArchive.SetID(static_cast<uint>(-1));
    }
    Reset();
}

// Linux XP2 RVA 0x2ba4dd0
void Units::InitializeResourceCosts() {
    const auto& units = Definitions::GetUnitDefinitions();
    auto it = units.begin();
    auto end = units.end();
    for (; it != end; ++it) {
        const int index = static_cast<int>((*it)->GetCollectionIndex());
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find((*it)->GetTypeHash());
        int resourceCost = 0;
        if (xp2) {
            resourceCost = xp2->GetResourceCost();
            resourceCost = Rules::Economic::Get().AdjustForGameSpeed(resourceCost);
        }
        m_aiCurrentUnitResourceCost.edit()[index] = resourceCost;
    }
}

// Linux XP2 RVA 0x2ba5b60
int Units::RecomputeResourceCost(UnitTypes eUnit) {
    const int index = static_cast<int>(eUnit);
    int resourceCost = 0;
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(index));
    if (unit->GetStrategicResource()) {
        const auto* xp2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
        if (xp2) {
            const int baseCost = xp2->GetResourceCost();
            const int adjustedCost = Rules::Economic::Get().AdjustForGameSpeed(baseCost);
            if (baseCost > 0) resourceCost = adjustedCost > 0 ? adjustedCost : 1;
            else resourceCost = adjustedCost;
        }
    }
    m_aiCurrentUnitResourceCost.edit()[static_cast<std::uint64_t>(index)] = resourceCost;
    return resourceCost;
}

// Linux XP2 RVA 0x2ba5980
int Units::RecomputeCost(UnitTypes eUnit) {
    const Definition::UnitReference kUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    CostProgressionModels eModel = Definition::Utility::NameToCostProgressionModel(
        kUnitInfo->GetCostProgressionModelHash());
    int iBaseCost = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit))->GetCost();
    int iUpdatedCost = iBaseCost;
    int iParam1 = kUnitInfo->GetCostProgressionParam1();

    switch (eModel) {
    case CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
    case CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
        int iData1 = m_pkParent->GetStats().GetNumUnitsConstructed(eUnit);
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    case CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES: {
        int iData1 = m_pkParent->GetStats().GetNumUnitsOfType(
            eUnit, MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    case CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
        int iData1 = std::max(m_pkParent->GetTechs().GetPercentCompleteAllTechs(),
                              m_pkParent->GetCulture().GetPercentCompleteAllCivics());
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            eModel, iBaseCost, iParam1, iData1, m_pkParent.edit());
        break;
    }
    default:
        break;
    }

    iUpdatedCost = Rules::Economic::Get().AdjustForGameSpeed(iUpdatedCost);
    m_aCurrentUnitCost.edit()[static_cast<std::uint64_t>(eUnit)] = iUpdatedCost;
    return iUpdatedCost;
}

// Linux XP2 RVA 0x2ba2a30
void Units::SetCanEverTrain() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_unitBuildMap.edit().clear();
    const uint unitCount = units.GetCount();
    const UnitTypes noUnit = static_cast<UnitTypes>(-1);
    m_unitBuildMap.edit().resize(unitCount, noUnit);

    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const auto& playerConfiguration = configuration.GetPlayerConfiguration(
        static_cast<uint>(m_pkParent->GetID()));
    const auto civilizationType = playerConfiguration.GetCivilizationTypeID();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    auto civilizationLevelType = m_pkParent->GetLevel();
    const auto* civilizationLevel = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(civilizationLevelType));
    const auto& leaderConfiguration = configuration.GetPlayerConfiguration(
        static_cast<uint>(m_pkParent->GetID()));
    const auto leaderType = leaderConfiguration.GetLeaderTypeID();
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));

    for (auto* const& unit : units) {
        if (FindFreePass(static_cast<UnitTypes>(unit->GetCollectionIndex()))) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = static_cast<UnitTypes>(unit->GetCollectionIndex());
            continue;
        }
        if (m_unitBuildMap.get()[unit->GetCollectionIndex()] != noUnit) continue;

        m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
            static_cast<UnitTypes>(unit->GetCollectionIndex());
        switch (civilizationLevelType) {
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x36816838u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xcfccbbbeu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0xa536e7ceu);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        case CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV: {
            const Data::TypedVariant* const pkCanTrainProp = unit->FindProperty(0x29fc499u);
            if (pkCanTrainProp && !static_cast<bool>(*pkCanTrainProp)) {
                m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            }
            break;
        }
        default:
            break;
        }
        if (!unit->IsCanTrain()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            continue;
        }
        if (unit->IsFoundCity() && civilizationLevel &&
            !civilizationLevel->IsCanFoundCities()) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
            continue;
        }

        if (!unit->GetTraitReference()) continue;
        m_unitBuildMap.edit()[unit->GetCollectionIndex()] = noUnit;
        bool canBuild = m_pkParent->IsBarbarian() && unit->IsAllowBarbarians();
        if (civilization && !canBuild) {
            for (const auto& trait : civilization->GetTraitCollection()) {
                if (trait == unit->GetTraitReference()) {
                    canBuild = true;
                    break;
                }
            }
        }
        const auto* currentLeader = leader;
        while (!canBuild && currentLeader) {
            for (const auto& trait : currentLeader->GetTraitCollection()) {
                if (trait == unit->GetTraitReference()) {
                    canBuild = true;
                    break;
                }
            }
            currentLeader = currentLeader->GetInheritLeaderReference();
        }
        if (canBuild) {
            m_unitBuildMap.edit()[unit->GetCollectionIndex()] =
                static_cast<UnitTypes>(unit->GetCollectionIndex());

            const auto& replaces = unit->GetReplacesCollection();
            for (const auto& replacement : replaces) {
                if (!replacement) continue;
                const auto* baseUnit = replacement->GetBaseUnitReference();
                if (baseUnit) {
                    const uint baseUnitIndex = baseUnit->GetCollectionIndex();
                    const auto replacementType = static_cast<UnitTypes>(unit->GetCollectionIndex());
                    m_unitBuildMap.edit()[baseUnitIndex] = replacementType;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

// Linux XP2 RVA 0x2ba5590
Unit::Instance* Units::Find(UnitTypes type) const {
    auto it = std::find_if(m_kUnits.Begin(), m_kUnits.End(), [&type](const Unit::Instance& unit) {
        return unit.GetType() == type;
    });
    if (it != m_kUnits.End()) return const_cast<Unit::Instance*>(&*it);
    return nullptr;
}

// Linux XP2 RVA 0x2ba5c70
bool Units::CanEmbark(UnitTypes eUnit) const {
    if (m_pkParent->IsBarbarian()) return false;
    if (Context::Globals::GetParameters()->UNLOCK_EMBARKATION()) return true;
    if (HasEmbarkUnitPass(eUnit)) return true;

    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    if (!unit) return false;

    const auto& technologies = Definitions::GetTechnologyDefinitions();
    for (auto it = technologies.begin(); it != technologies.end(); ++it) {
        if (!m_pkParent->GetTechs().HasTech(TechTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->IsEmbarkAll()) return true;
        if ((*it)->GetEmbarkUnitType() &&
            std::strcmp((*it)->GetEmbarkUnitType(), unit->GetUnitType()) == 0) return true;
    }

    const auto& civics = Definitions::GetCivicDefinitions();
    for (auto it = civics.begin(); it != civics.end(); ++it) {
        if (!m_pkParent->GetCulture().HasCivic(CivicTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->IsEmbarkAll()) return true;
        if ((*it)->GetEmbarkUnitType() &&
            std::strcmp((*it)->GetEmbarkUnitType(), unit->GetUnitType()) == 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5720
int Units::GetNumUnitsOfPromotionClass(const char* promotionClass) const {
    int count = 0;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        const char* unitPromotionClass = it->GetDefinition()->GetPromotionClass();
        if (!it->IsDelayedDeath() && unitPromotionClass &&
            Platform::strcmp(unitPromotionClass, promotionClass) == 0) {
            const MilitaryFormationTypes formationType = it->GetMilitaryFormation();
            if (formationType == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
                count += 2;
            } else {
                if (formationType == MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                    count += 3;
                else
                    count += 1;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x2ba5fa0
void Units::SetBannedProductionYield(YieldTypes eNewYield) {
    m_eBannedProductionYield = eNewYield;
    if (m_eBannedProductionYield == YieldTypes::OLD_YIELD_PRODUCTION) {
        auto& cities = m_pkParent->EditCities();
        auto it = cities.begin();
        auto end = cities.end();
        for (; it != end; ++it) {
            auto& city = *it;
            const UnitTypes unit = city.GetBuildQueue().GetCurrentProductionUnit();
            if (unit != UnitTypes(-1)) {
                const auto* definition = Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(unit));
                if (Definition::Utility::NameToFormationClassType(
                        definition->GetFormationClassHash()) != FormationClassTypes(2)) {
                    city.EditBuildQueue().PopFront();
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ba6af0
const UnitHashCountHashMap* Units::GetAddOnDistrictFounding(
    uint32 districtHash, uint32* foundDistrictHash) const {
    auto found = m_aiAddOnDistrictFounding.get().find(districtHash);
    if (found != m_aiAddOnDistrictFounding.get().end()) {
        if (foundDistrictHash) *foundDistrictHash = districtHash;
        return &found->second;
    }
    const auto* districtReplace = Definitions::GetDistrictReplaceDefinitions().Find(districtHash);
    if (districtReplace) {
        const uint baseDistrictHash = Utilities::MakeHash(districtReplace->GetReplacesDistrictType());
        found = m_aiAddOnDistrictFounding.get().find(baseDistrictHash);
        if (found != m_aiAddOnDistrictFounding.get().end()) {
            if (foundDistrictHash) *foundDistrictHash = baseDistrictHash;
            return &found->second;
        }
    }
    if (foundDistrictHash) *foundDistrictHash = static_cast<uint32>(-1);
    return nullptr;
}

// Linux XP2 RVA 0x2ba60b0
void Units::ChangeExtraUnitCopyTag(std::string sTag, int iChange) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (auto it = units.begin(); it != units.end(); ++it) {
        const uint unitHash = (*it)->GetTypeHash();
        const int unitIndex = static_cast<int>((*it)->GetCollectionIndex());
        if (Context::Globals::GetTags()->HasTag(unitHash, sTag)) {
            m_aiExtraUnitCopy.edit()[unitIndex] += iChange;
        }
    }
}

// Linux XP2 RVA 0x2ba6c30
uint Units::GetNextExtractingArchaeologistID() const {
    RecycledIDContainer<Unit::Instance, 8, 16>::const_iterator it;
    it = Begin();
    const Unit::Instance* unit = nullptr;
    for (; it != End(); it++) {
        const Unit::Instance& currentUnit = *it;
        if (currentUnit.GetArchaeology().IsChoosingArtifact()) {
            unit = &currentUnit;
            break;
        }
    }
    return unit ? unit->GetID() : static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2ba6d00
bool Units::ChangeBasePromotionCount(UnitTypes eUnit, UnitPromotionTypes ePromotion, int iDelta) {
    if (eUnit == UnitTypes(-1) || ePromotion == UnitPromotionTypes(-1)) return false;

    bool found = false;
    for (uint i = 0; i < m_BasePromotions.get().size(); ++i) {
        BasePromotion entry = m_BasePromotions.edit()[i];
        if (entry.m_eUnit == eUnit && entry.m_ePromotion == ePromotion) {
            entry.m_iCount += iDelta;
            found = true;
            if (entry.m_iCount <= 0) {
                m_BasePromotions.edit().erase(&entry);
                break;
            }
        }
    }

    if (iDelta > 0 && !found) {
        BasePromotion entry;
        entry.m_eUnit = eUnit;
        entry.m_ePromotion = ePromotion;
        entry.m_iCount = iDelta;
        m_BasePromotions.edit().push_back(entry);
        found = true;
    }
    return found;
}

// Linux XP2 RVA 0x2ba6e10
bool Units::AddRandomBasePromotion(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return false;
    const Definition::Unit* unitDefinition = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(eUnit));
    const uint promotionClass = unitDefinition->GetPromotionClassHash();
    eastl::vector<UnitPromotionTypes, eastl::allocator> candidates;
    for (const auto* promotion : Definitions::GetUnitPromotionDefinitions()) {
        if (promotionClass == promotion->GetPromotionClassHash()) {
            if (!HasBasePromotion(eUnit, static_cast<UnitPromotionTypes>(
                    promotion->GetCollectionIndex()))) {
                candidates.push_back(static_cast<UnitPromotionTypes>(promotion->GetCollectionIndex()));
            }
        }
    }
    UnitPromotionTypes promotion = UnitPromotionTypes(-1);
    const int iNumPromotionsInClass = static_cast<int>(candidates.size());
    if (iNumPromotionsInClass > 0) {
        promotion = candidates[GameCore::Context::Globals::GetGame()->GetRandNum(
            static_cast<unsigned short>(iNumPromotionsInClass), "Random Base Promotion")];
    }
    const bool added = ChangeBasePromotionCount(eUnit, promotion, 1);
    if (added) AssignBasePromotionsToUnits();
    return added;
}

// Linux XP2 RVA 0x2ba6370
void Units::GenerateRandomPromotions(UnitTypes eUnit, IDType iUnitID) {
    const Definition::UnitCollection& units = Definitions::GetUnitDefinitions();
    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(),
                                             &Game::Instance::GetRandNum);
    const auto* unit = units.At(static_cast<uint>(eUnit));
    const int numChoices = unit->GetNumRandomChoices();
    eastl::vector<UnitPromotionTypes, eastl::allocator> promotions;

    if (UnitTypeReceievesUnlimitedPromotionChoices(eUnit)) {
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                promotions.push_back(selection.m_ePromotion);
            }
        }
    } else {
        Utilities::WeightedVector<RandomPromotionSelection, 20> weighted;
        for (const auto& selection : m_PromotionSelections.get()) {
            if (Rules::Combat::Get().IsPromotionOfValidClass(eUnit, selection.m_ePromotion)) {
                weighted.push_back(selection, 1);
            }
        }

        eastl::vector<RandomPromotionSelection, eastl::allocator> selected;
        while (weighted.size() != 0) {
            selected.push_back(weighted.RemoveAtRandom(&random, "Random Promotion"));
        }
        eastl::sort(selected.begin(), selected.end(),
                    [](RandomPromotionSelection a, RandomPromotionSelection b) {
                        return b.m_iTimesSelected > a.m_iTimesSelected;
                    });

        for (uint i = 0; promotions.size() < static_cast<uint>(numChoices) &&
                        i < selected.size(); ++i) {
            promotions.push_back(static_cast<UnitPromotionTypes>(selected[i].m_ePromotion));
        }
    }

    for (auto& promotion : promotions) {
        ProposedPromotion proposed;
        proposed.m_ePromotion = promotion;
        proposed.m_iUnitID = iUnitID;
        m_ProposedPromotions.edit().push_back(proposed);
    }
}

// Linux XP2 RVA 0x2ba7360
void Units::DoTurnActivate() {
    Definitions::GetUnitDefinitions();
    const auto& resources = Definitions::GetResourceDefinitions();
    m_aiUnitFuelDemands.edit().clear();
    m_aiUnitFuelDemands.edit().resize(resources.GetCount(), 0);

    for (auto& unit : m_kUnits) {
        unit.m_bHiddenVisibilityForfeited = false;
        if (unit.GetIgnoreResourceMaintenance()) continue;

        const auto eUnit = unit.GetType();
        const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (!pUnitInfo) continue;
        const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
        if (!pUnitXP2Info) continue;
        const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
        if (!fuel) continue;

        const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
        if (strategic) {
            m_aiUnitFuelDemands.edit()[strategic->GetCollectionIndex()] +=
                pUnitXP2Info->GetResourceMaintenanceAmount();
        }
    }

    Reporting::Event::BeginBlock(0x1153df52);
    if (m_pkParent->IsMajor()) {
        auto& kPlayerResources = Context::Globals::EditPlayer(m_pkParent->GetID()).EditResources();
        for (uint i = 0; i < m_aiUnitFuelDemands.get().size(); ++i) {
            const int iFuelDemand = m_aiUnitFuelDemands.get()[i];
            if (iFuelDemand <= 0) continue;

            const ResourceTypes eFuelType = static_cast<ResourceTypes>(i);
            const int availableFuel = kPlayerResources.GetResourceAmount(
                eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (availableFuel < iFuelDemand) {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -availableFuel);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, availableFuel, ResourceUsageType::RESOURCE_USAGE_UNIT);

                const int iDeficit = iFuelDemand - availableFuel;
                const int iPercentDeficit = iDeficit * 100 / iFuelDemand;
                const FixedPoint xMaxReduction(
                    Context::Globals::GetParameters()->UNIT_MAX_STR_REDUCTION_INSUFFICIENT_RESOURCES());
                const FixedPoint xPercentDeficit(static_cast<float>(iPercentDeficit) * 0.01f);
                const FixedPoint xReduction = xPercentDeficit * xMaxReduction;

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(xReduction.AsInt());
                    if (Context::Globals::ObserverCanSeePlayer(unit.GetOwner())) {
                        const auto* resource = pUnitXP2Info->GetResourceReference();
                        if (resource) {
                            Localization::String szMessage = Localization::Lookup(
                                "LOC_WORLD_UNIT_LOW_FUEL_WARNING_FLOATER");
                            szMessage << Localization::Lookup(resource->GetName());
                            Reporting::Event::Send(0x45b517d6,
                                                   unit.GetComponentID(), unit.GetLocation(), szMessage);
                        }
                    }
                }
            } else {
                kPlayerResources.ChangeResourceAmount(
                    eFuelType, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iFuelDemand);
                Game::Climate::Manager::Edit().ConsumeResource(
                    m_pkParent->GetID(), eFuelType, iFuelDemand, ResourceUsageType::RESOURCE_USAGE_UNIT);

                for (auto& unit : m_kUnits) {
                    const auto eUnit = unit.GetType();
                    const auto pUnitInfo = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
                    if (!pUnitInfo) continue;
                    const auto pUnitXP2Info = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash());
                    if (!pUnitXP2Info) continue;
                    const auto fuel = pUnitXP2Info->GetResourceMaintenanceType();
                    if (!fuel) continue;
                    const auto* strategic = resources.Find(pUnitXP2Info->GetResourceMaintenanceTypeHash());
                    if (!strategic || strategic->GetCollectionIndex() != i) continue;

                    unit.EditCombatModifiers().SetFuelStrengthReductionModifier(0);
                }
            }
        }
    }
    Reporting::Event::EndBlock(0x1153df52);
}

// Linux XP2 RVA 0x2ba79e0
void Units::DoEndTurn() {
    if (!m_kUnits.Size()) return;

    int waterDamageBase = Context::Globals::GetParameters()->PLOT_WATER_DAMAGE_BASE();
    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> destroyUnits;
    for (auto itr = m_kUnits.Begin(); itr != m_kUnits.End(); ++itr) {
        if ((*itr).IsDelayedDeath()) {
            destroyUnits.push_back(&*itr);
            continue;
        }
        if (m_pkParent->IsBarbarian()) continue;

        Unit::Instance* pUnit = Find(itr->GetID());
        const PlayerTypes eOwner = pUnit->GetOwner();
        const PlotCoord& kLocation = pUnit->GetLocation();
        const Map::Plot::Instance* pkPlot = Context::Globals::GetMap()->GetPlot(kLocation);
        if (pkPlot) {
            if (Game::Fallout::Manager::GetInstance().GetFalloutTurnsRemaining(pkPlot->GetIndex()) > 0) {
                const auto* delayedDamageVariant = pkPlot->GetDynamicProperties().FindVariant(0x170a779fu);
                if (!delayedDamageVariant || static_cast<int>(*delayedDamageVariant) <
                        Context::Globals::GetGame()->GetCurrentGameTurn()) {
                    int iContaminationDamage = Game::Fallout::Manager::GetInstance().GetFalloutDamage();
                    int iFalloutResistPercent = pUnit->GetCombatModifiers().GetWMDFalloutResistance();
                    if (iFalloutResistPercent > 0) {
                        const int reduction = (FixedPoint(static_cast<float>(iFalloutResistPercent) * 0.01f) *
                            FixedPoint(iContaminationDamage)).AsInt();
                        iContaminationDamage -= reduction;
                    }

                    Unit::Manager::Edit().ChangeDamage(pUnit, iContaminationDamage, PlayerTypes(-1));
                    if (pUnit->IsDead()) {
                        Reporting::Event::Send(0x705fc8ec,
                                               pUnit->GetComponentID(), static_cast<int>(pUnit->GetType()));
                        Reporting::Event::Send(0x754cbd1b, pUnit->GetComponentID());
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                        Localization::String szSummary =
                            Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_RADIATION_POISONING");
                        szSummary << Unit::CManager::GetTypeName(pUnit);
                        Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                      kLocation, szMessage, szSummary);
                    }
                    pUnit->SetEligibleToHeal(false);
                }
            }

            if (waterDamageBase != 0 && pkPlot->IsWater()) {
                int curWaterDamage = waterDamageBase;
                int waterDamageResistPercent = pUnit->GetCombatModifiers().GetWaterDamageResistance();
                if (waterDamageResistPercent > 0) {
                    const int reduction = (FixedPoint(static_cast<float>(waterDamageResistPercent) * 0.01f) *
                        FixedPoint(curWaterDamage)).AsInt();
                    curWaterDamage -= reduction;
                }

                Unit::Manager::Edit().ChangeDamage(pUnit, curWaterDamage, PlayerTypes(-1));
                if (pUnit->IsDead()) {
                    Reporting::Event::Send(0x754cbd1b, pUnit->GetComponentID());
                    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                    Localization::String szSummary =
                        Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_TO_WATER_DAMAGE");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
            }
        }

        const Data::TypedVariant *const pkLifespanProp =
            pUnit->GetDynamicProperties().FindVariant(0xb16c65f9u);
        if (pkLifespanProp) {
            int iLifespanRemaining = static_cast<int>(*pkLifespanProp);
            if (iLifespanRemaining > 0) {
                --iLifespanRemaining;
                pUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iLifespanRemaining);
                Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pUnit, 0xb16c65f9u);
            }

            if (iLifespanRemaining <= 0) {
                Reporting::Event::Send(0x35c46e9e, pUnit->GetComponentID());
                Localization::String szMessage("");
                Localization::String szSummary("");
                if (pUnit->IsHero()) {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_HERO_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);

                    Data::TypedVariantVectorMap kVarMap;
                    kVarMap.SetVariant(0x53777b05u, kLocation.x);
                    kVarMap.SetVariant(0x4a6c4a44u, kLocation.y);
                    kVarMap.SetVariant(0x79677747u, static_cast<int>(pUnit->GetHero().GetClass()));
                    Reporting::Notification::Send(eOwner, 0xd1b78a2b,
                                                  szMessage, szSummary, kVarMap);
                } else {
                    szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_MESSAGE");
                    szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_LOST_LIFESPAN_EXPIRED_SUMMARY");
                    szSummary << Unit::CManager::GetTypeName(pUnit);
                    Reporting::Notification::Send(eOwner, 0x3f11d594,
                                                  kLocation, szMessage, szSummary);
                }
                pUnit->SetEligibleToHeal(false);
                Unit::Manager::Edit().Kill(pUnit, true, PlayerTypes(-1));
            }
        }

        {
            const auto* pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pUnit->GetPlot() &&
                (!pLastTile || static_cast<int>(*pLastTile) != pUnit->GetPlot()->GetIndex())) {
                Rules::Improvements::Get().UnitTakeMovementDamage(
                    pUnit, pUnit->GetPlot()->GetLocation());
            }
            pLastTile = pUnit->GetDynamicProperties().FindVariant(0xa281ca07u);
            if (pLastTile && pUnit->GetPlot() &&
                static_cast<int>(*pLastTile) == pUnit->GetPlot()->GetIndex()) {
                pUnit->SetEligibleToHeal(false);
            }
            pUnit->EditDynamicProperties().SetVariant(0xa281ca07u, -1);
        }

        if (pUnit->IsHero()) pUnit->EditHero().DoEndTurn();
        Unit::Manager::Edit().Heal(pUnit);

        UnitActivityTypes eActivityType = pUnit->GetActivityType();
        if (eActivityType == UnitActivityTypes::ACTIVITY_HOLD) {
            if (!pUnit->IsHuman() && pUnit->GetFortifyTurns()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        } else if (eActivityType == UnitActivityTypes::ACTIVITY_HEAL) {
            if (pUnit->IsHuman() && !pUnit->IsAutomated() && pUnit->GetDamage()) continue;
            Unit::Operations::Manager::Edit().SetActivityType(pUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        }
    }

    for (auto unit : destroyUnits) Destroy(unit);
}

// Linux XP2 RVA 0x2ba8410
void Units::DoTechUpdates() {
    if (!m_kUnits.Size()) return;
    for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) {
        if ((*it).IsDelayedDeath()) continue;
        auto* unit = Find(it->GetID());
        if (!unit) continue;
        auto* formation = unit->EditFormation();
        if (formation) formation->UpdateTechUnlocks();
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

void Units::AddEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit != UnitTypes(-1)) m_aUnitEmbarkationPass.edit().push_back(eUnit);
}

void Units::RemoveEmbarkUnitPass(UnitTypes eUnit) {
    if (eUnit == UnitTypes(-1)) return;
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    for (auto unit : m_aUnitEmbarkationPass.get()) {
        if (!removed && unit == eUnit) removed = true;
        else kept.push_back(unit);
    }
    m_aUnitEmbarkationPass.edit() = kept;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba8840
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ProposedPromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ba8890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BasePromotion & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ba87f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::RandomPromotionSelection & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5890
void Units::RemoveFreePass(UnitTypes eUnit) {
    ::Types::Vector<UnitTypes, ::Types::LinearAlloc::Default<1, 0> > remaining;
    const auto& current = m_aUnitFreePass.get();
    auto it = current.begin();
    for (; it != current.end(); ++it) {
        const UnitTypes currentUnit = *it;
        if (currentUnit != eUnit) remaining.push_back(currentUnit);
    }
    m_aUnitFreePass.edit() = remaining;
    SetCanEverTrain();
}

// Linux XP2 RVA 0x2ba5830
bool Units::FindFreePass(UnitTypes eUnit) const {
    const auto& entries = m_aUnitFreePass.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (*it == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba5e40
bool Units::HasEmbarkUnitPass(UnitTypes eUnit) const {
    for (auto type : m_aUnitEmbarkationPass.get()) {
        if (type == eUnit) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba6730
void Units::SetPromotionSelected(IDType iUnitID, UnitPromotionTypes ePromotion,
                                 bool bClearProposals) {
    auto found = eastl::find_if(m_PromotionSelections.edit().begin(),
                                m_PromotionSelections.edit().end(),
                                [&ePromotion](const RandomPromotionSelection& selection) {
                                    return selection.m_ePromotion == ePromotion;
                                });
    if (found != m_PromotionSelections.edit().end()) ++found->m_iTimesSelected;

    if (bClearProposals) {
        eastl::vector<ProposedPromotion, eastl::allocator> proposals = m_ProposedPromotions.get();
        m_ProposedPromotions.edit().clear();
        auto it = proposals.begin();
        const auto end = proposals.end();
        for (; it != end; ++it) {
            if (it->m_iUnitID != iUnitID) m_ProposedPromotions.edit().push_back(*it);
        }
    }
}

// Linux XP2 RVA 0x2ba6f70
bool Units::HasBasePromotion(UnitTypes eUnit, UnitPromotionTypes ePromotion) {
    for (const auto& row : m_BasePromotions.get()) {
        if (row.m_eUnit == eUnit && row.m_ePromotion == ePromotion) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ba7120
eastl::vector<UnitPromotionTypes, eastl::allocator> Units::GetUnitBasePromotions(UnitTypes eUnit) {
    eastl::vector<UnitPromotionTypes, eastl::allocator> result;
    if (eUnit != UnitTypes(-1) &&
        Definitions::GetUnitDefinitions().GetCount() > static_cast<uint>(eUnit)) {
        for (const auto promotion : m_BasePromotions.get()) {
            if (promotion.m_eUnit == eUnit) result.push_back(promotion.m_ePromotion);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2ba7290
uint Units::GetUnitIDs(Units::UnitIDArray & kIDs) const {
    kIDs.clear();
    if (m_kUnits.Size()) {
        for (auto it = m_kUnits.Begin(); it != m_kUnits.End(); ++it) kIDs.push_back((*it).GetID());
    }
    return kIDs.size();
}

// Linux XP2 RVA 0x2ba86d0
AutoVariableString RandomPromotionSelection::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iTimesSelected = %i", m_ePromotion, m_iTimesSelected);
    return text;
}

// Linux XP2 RVA 0x2ba8730
AutoVariableString ProposedPromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iUnitID = %i", m_ePromotion, m_iUnitID);
    return text;
}

// Linux XP2 RVA 0x2ba8790
AutoVariableString BasePromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eUnit = %i, m_ePromotion = %i, m_iCount = %i", m_eUnit, m_ePromotion, m_iCount);
    return text;
}

} // namespace GameCore::Player
