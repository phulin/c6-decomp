#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitPromotionClassDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include <algorithm>
#include <utility>
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.parts/UnitOperation_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.parts/UnitOperation_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_MODE.parts/Unit_MODE.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include <climits>
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariable.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include <cstdint>

namespace Serialization {

static const int HealthModifiers_CurrentVersion = 2;
static const int HealthReligionModifiers_CurrentVersion = 1;
static const int MovementModifiers_CurrentVersion = 8;
static const int SightModifiers_CurrentVersion = 1;
static const int AttackRangeModifiers_CurrentVersion = 1;
static const int CurrentVersion = 28;

template<class T>
OStream& operator<<(OStream&, const ::Types::HashTable<T, 1, 0>&);
template<class T>
IStream& operator>>(IStream&, ::Types::HashTable<T, 1, 0>&);

// Linux XP2 RVA 0x2c241d0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthModifiers& value) {
    stream << HealthModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHeal;
    stream << value.m_iExtraNeutralHeal;
    stream << value.m_iExtraFriendlyHeal;
    stream << value.m_bCanHealAfterAction;
    return stream;
}

// Linux XP2 RVA 0x2c242a0
OStream& operator<<(OStream& stream, const GameCore::Unit::HealthReligionModifiers& value) {
    stream << HealthReligionModifiers_CurrentVersion;
    stream << value.m_iExtraEnemyHealReligion;
    stream << value.m_iExtraNeutralHealReligion;
    stream << value.m_iExtraFriendlyHealReligion;
    stream << value.m_bCanHealAfterActionReligion;
    return stream;
}

// Linux XP2 RVA 0x2c24bd0
OStream& operator<<(OStream& stream, const GameCore::Unit::MovementModifiers& value) {
    stream << MovementModifiers_CurrentVersion;
    stream << value.m_iExtraMoves;
    stream << value.m_iClearTerrainStartMovement;
    stream << value.m_bEnterForeignLands;
    stream << value.m_bIgnoreRivers;
    stream << value.m_bIgnoreCliffs;
    stream << value.m_bIgnoreShores;
    stream << value.m_bEscortMobility;
    stream << value.m_iFriendlyTerritoryStartMovement;
    stream << value.m_iEnemyTerritoryStartMovement;
    stream << value.m_bCanParadrop;
    stream << value.m_iJumpRange;
    return stream;
}

// Linux XP2 RVA 0x2c24e30
OStream& operator<<(OStream& stream, const GameCore::Unit::SightModifiers& value) {
    stream << SightModifiers_CurrentVersion;
    stream << value.m_iSightRange;
    stream << value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24e70
IStream& operator>>(IStream& stream, GameCore::Unit::SightModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iSightRange;
    stream >> value.m_eCanSeeHiddenType;
    return stream;
}

// Linux XP2 RVA 0x2c24eb0
OStream& operator<<(OStream& stream, const GameCore::Unit::AttackRangeModifiers& value) {
    stream << AttackRangeModifiers_CurrentVersion;
    stream << value.m_iAttackRange;
    return stream;
}

// Linux XP2 RVA 0x2c24ee0
IStream& operator>>(IStream& stream, GameCore::Unit::AttackRangeModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iAttackRange;
    return stream;
}

// Linux XP2 RVA 0x2c22d00
OStream& operator<<(OStream& stream, const GameCore::Unit::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_eTypeIndex;
    stream << value.m_eAIType;
    stream << value.m_aiController;
    stream << value.m_aiGoal;
    stream << value.m_kLocation;
    stream << value.m_eFacingDirection;
    stream << value.m_eOwner;
    stream << value.m_eOriginalOwner;
    stream << value.m_bIsLevied;
    stream << value.m_formationID;
    stream << value.m_eMilitaryFormation;
    stream << value.m_eAutomation;
    stream << value.m_eActivity;
    stream << value.m_iDamage;
    stream << value.m_iFortifyTurns;
    stream << value.m_iUpgradeDiscount;
    stream << value.m_xMovesRemaining;
    stream << value.m_iAttacksRemaining;
    stream << value.m_iOperationTimer;
    stream << value.m_iBuildCharges;
    stream << value.m_iParkCharges;
    stream << value.m_iActionCharges;
    stream << value.m_iAirSlotModifier;
    stream << value.m_bDominantConquer;
    stream << value.m_iBarbarianTribeIndex;
    EnumToStream(stream, value.m_eBarbarianPlayerTarget);
    stream << value.m_iDisasterCharges;
    stream << value.m_iEraStrengthModifier;
    stream << value.m_bEmbarked;
    stream << value.m_bDelayedDeath;
    stream << value.m_bImmobile;
    stream << value.m_bProcessedTurn;
    stream << value.m_bNeedsMovementCompletion;
    stream << value.m_bEligibleToHeal;
    stream << value.m_bHasHiddenVisibility;
    stream << value.m_bHiddenVisibilityForfeited;
    stream << value.m_bIgnoreTerrainCost;
    stream << value.m_bIgnoreZOC;
    stream << value.m_bExertZOC;
    stream << value.m_bCanSeeThroughFeatures;
    stream << value.m_bCanSeeThroughTerrain;
    stream << value.m_bAttackAfterMoving;
    stream << value.m_iMoveAfterAttacking;
    stream << value.m_bNeedsAttention;
    stream << value.m_bIgnoreResourceMaintenance;
    stream << value.m_kHealthModifiers;
    stream << value.m_kHealthReligionModifiers;
    stream << value.m_kCombatModifers;
    stream << value.m_kMovementModifiers;
    stream << value.m_kSightModifiers;
    stream << value.m_kAttackRangeModifiers;
    stream << value.m_kSightPlots;

    WriteIndexHashArray(stream, &value.m_aiAbilitiesPossessed.get().front(),
                        GameCore::Definitions::GetUnitAbilityDefinitions());
    WriteIndexHashArray(stream, &value.m_abInvalidTerrainTypes.get().front(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, &value.m_abIgnoreTerrainTypes.get().front(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, &value.m_abIgnoreFeatureTypes.get().front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexHashArray(stream, &value.m_aiBonusPointsPerKill.get().front(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    WriteIndexHashArray(stream, &value.m_aiBonusPointsPerKillStrength.get().front(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_aiBypassWallsPromotionClass.get();
    stream << value.m_aiEnableWallAttackPromotionClass.get();
    stream << value.m_kExperience;
    stream << value.m_kGreatPerson;
    stream << value.m_kReligion;
    stream << value.m_kRockBand;
    stream << value.m_kTrade;
    stream << value.m_kArchaeology;
    stream << value.m_kEspionage;
    stream << value.m_kAttributes;
    stream << value.m_kOperations;
    stream << value.m_kOperationsDisabled;
    stream << value.m_kHero;
    value.m_kProperties.get().Serialize(stream, Data::VariantSerializationOptions(1));
    return stream;
}

// Linux XP2 RVA 0x2c231f0
IStream& operator>>(IStream& stream, GameCore::Unit::Instance& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    stream >> value.m_id;
    stream >> value.m_eTypeIndex;
    const auto* unitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned int>(value.m_eTypeIndex.get()));
    stream >> value.m_eAIType;
    stream >> value.m_aiController;
    stream >> value.m_aiGoal;
    stream >> value.m_kLocation;
    stream >> value.m_eFacingDirection;
    stream >> value.m_eOwner;
    stream >> value.m_eOriginalOwner;
    ReadVersioned(stream, value.m_bIsLevied, iVersion, 9,
                  value.m_eOwner != value.m_eOriginalOwner.get());
    stream >> value.m_formationID;
    value.m_pkFormation = GameCore::Context::Globals::GetPlayer(value.m_eOwner.get())
                              .GetFormations().Find(value.m_formationID.get());
    stream >> value.m_eMilitaryFormation;
    stream >> value.m_eAutomation;
    stream >> value.m_eActivity;
    stream >> value.m_iDamage;
    stream >> value.m_iFortifyTurns;
    stream >> value.m_iUpgradeDiscount;
    stream >> value.m_xMovesRemaining;
    ReadVersioned(stream, value.m_iAttacksRemaining.edit(), iVersion, 8, 1);
    stream >> value.m_iOperationTimer;
    stream >> value.m_iBuildCharges;
    ReadVersioned(stream, value.m_iParkCharges.edit(), iVersion, 16, 0);
    ReadVersioned(stream, value.m_iActionCharges.edit(), iVersion, 25, 0);
    ReadVersioned(stream, value.m_iAirSlotModifier.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bDominantConquer.edit(), iVersion, 6, false);
    stream >> value.m_iBarbarianTribeIndex;
    ReadVersioned(stream, value.m_eBarbarianPlayerTarget, iVersion, 12,
                  static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iDisasterCharges.edit(), iVersion, 23,
                  value.m_iDisasterCharges);
    ReadVersioned(stream, value.m_iEraStrengthModifier.edit(), iVersion, 24, 0);

    stream >> value.m_bEmbarked;
    stream >> value.m_bDelayedDeath;
    stream >> value.m_bImmobile;
    stream >> value.m_bProcessedTurn;
    stream >> value.m_bNeedsMovementCompletion;
    stream >> value.m_bEligibleToHeal;
    stream >> value.m_bHasHiddenVisibility;
    ReadVersioned(stream, value.m_bHiddenVisibilityForfeited, iVersion, 15, false);
    stream >> value.m_bIgnoreTerrainCost;
    stream >> value.m_bIgnoreZOC;
    ReadVersioned(stream, value.m_bExertZOC.edit(), iVersion, 2,
                  unitDefinition && unitDefinition->IsZoneOfControl());
    stream >> value.m_bCanSeeThroughFeatures;
    ReadVersioned(stream, value.m_bCanSeeThroughTerrain.edit(), iVersion, 18, false);
    stream >> value.m_bAttackAfterMoving;
    if (iVersion >= 28) {
        stream >> value.m_iMoveAfterAttacking;
    } else if (iVersion >= 3) {
        bool tempBool;
        stream >> tempBool;
        value.m_iMoveAfterAttacking = static_cast<int>(tempBool);
    }
    ReadVersioned(stream, value.m_bNeedsAttention.edit(), iVersion, 11, false);
    ReadVersioned(stream, value.m_bIgnoreResourceMaintenance.edit(), iVersion, 22, false);

    stream >> value.m_kHealthModifiers;
    ReadVersioned(stream, value.m_kHealthReligionModifiers.edit(), iVersion, 14,
                  value.m_kHealthReligionModifiers.edit());
    stream >> value.m_kCombatModifers;
    stream >> value.m_kMovementModifiers;
    stream >> value.m_kSightModifiers;
    stream >> value.m_kAttackRangeModifiers;
    if (iVersion >= 10) {
        stream >> value.m_kSightPlots;
    }

    const auto& rAbilityDefinitions = GameCore::Definitions::GetUnitAbilityDefinitions();
    const auto& rTerrainDefinitions = GameCore::Definitions::GetTerrainDefinitions();
    const auto& rFeatureDefinitions = GameCore::Definitions::GetFeatureDefinitions();
    const auto& rGreatPersonClassDefinitions =
        GameCore::Definitions::GetGreatPersonClassDefinitions();
    const auto& rPromotionClassDefinitions =
        GameCore::Definitions::GetUnitPromotionClassDefinitions();

    value.m_aiAbilitiesPossessed.edit().resize(rAbilityDefinitions.GetCount());
    if (iVersion >= 13) {
        ReadIndexHashArray(stream, &value.m_aiAbilitiesPossessed.edit().front(),
                           rAbilityDefinitions);
    } else {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > abilitiesPossessed;
        abilitiesPossessed.resize(rAbilityDefinitions.GetCount());
        ReadIndexHashArray(stream, &abilitiesPossessed.front(), rAbilityDefinitions);
        for (uint index = 0; index < rAbilityDefinitions.GetCount(); ++index) {
            value.m_aiAbilitiesPossessed.edit()[index] = abilitiesPossessed[index];
        }
    }

    value.m_abInvalidTerrainTypes.edit().resize(rTerrainDefinitions.GetCount());
    ReadIndexHashArray(stream, &value.m_abInvalidTerrainTypes.edit().front(), rTerrainDefinitions);
    value.m_abIgnoreTerrainTypes.edit().resize(rTerrainDefinitions.GetCount());
    value.m_abIgnoreFeatureTypes.edit().resize(rFeatureDefinitions.GetCount());
    value.m_aiBonusPointsPerKill.edit().resize(rGreatPersonClassDefinitions.GetCount());
    value.m_aiBonusPointsPerKillStrength.edit().resize(rGreatPersonClassDefinitions.GetCount());
    ReadIndexHashArrayVersioned(stream, &value.m_abIgnoreTerrainTypes.edit().front(),
                                rTerrainDefinitions, iVersion, 2, false);
    ReadIndexHashArrayVersioned(stream, &value.m_abIgnoreFeatureTypes.edit().front(),
                                rFeatureDefinitions, iVersion, 2, false);
    ReadIndexHashArrayVersioned(stream, &value.m_aiBonusPointsPerKill.edit().front(),
                                rGreatPersonClassDefinitions, iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, &value.m_aiBonusPointsPerKillStrength.edit().front(),
                                rGreatPersonClassDefinitions, iVersion, 27, 0);

    if (iVersion >= 21) {
        stream >> value.m_aiBypassWallsPromotionClass.edit();
        stream >> value.m_aiEnableWallAttackPromotionClass.edit();
    } else {
        const unsigned int count = rPromotionClassDefinitions.GetCount();
        Types::Vector<int, Types::LinearAlloc::Default<1, 0> > old_aiBypassWallsPromotionClass(count);
        Types::Vector<int, Types::LinearAlloc::Default<1, 0> > old_m_aiEnableWallAttackPromotionClass(count);
        ReadIndexHashArrayVersioned(stream, &old_aiBypassWallsPromotionClass.front(),
                                    rPromotionClassDefinitions, iVersion, 19, 0);
        ReadIndexHashArrayVersioned(stream, &old_m_aiEnableWallAttackPromotionClass.front(),
                                    rPromotionClassDefinitions, iVersion, 19, 0);
        for (uint32_t i = 0; i < count; ++i) {
            if (old_aiBypassWallsPromotionClass[i] > 0) {
                value.AddBypassWallsPromotionClass(
                    static_cast<GameCore::UnitPromotionClassTypes>(i));
            }
            if (old_m_aiEnableWallAttackPromotionClass[i] > 0) {
                value.AddEnableWallAttackPromotionClass(
                    static_cast<GameCore::UnitPromotionClassTypes>(i));
            }
        }
    }

    stream >> value.m_kExperience;
    stream >> value.m_kGreatPerson;
    stream >> value.m_kReligion;
    ReadVersioned(stream, value.m_kRockBand, iVersion, 17, value.m_kRockBand);
    stream >> value.m_kTrade;
    ReadVersioned(stream, value.m_kArchaeology, iVersion, 4, value.m_kArchaeology);
    ReadVersioned(stream, value.m_kEspionage, iVersion, 5, value.m_kEspionage);
    stream >> value.m_kAttributes;
    stream >> value.m_kOperations;
    ReadVersioned(stream, value.m_kOperationsDisabled, iVersion, 20,
                  value.m_kOperationsDisabled);
    ReadVersioned(stream, value.m_kHero, iVersion, 26, value.m_kHero);
    value.m_kProperties.edit().Unserialize(stream, nullptr);
    value.m_aiPlanner = nullptr;
    value.m_syncArchive.SetID(value.GetComponentID().GetBits());
    value.InitializePostLoad();
    return stream;
}

} // namespace Serialization

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c27640
void Instance::ChangeTerritoryHealing(GameCore::TerritoryTypes territory, int delta) {
    switch (territory) {
    case TerritoryTypes::ALL_TERRITORIES: return m_kHealthModifiers.edit().ChangeUniversalHealing(delta);
    case TerritoryTypes::FRIENDLY_TERRITORY: return m_kHealthModifiers.edit().ChangeFriendlyTerritoryHeal(delta);
    case TerritoryTypes::NEUTRAL_TERRITORY: return m_kHealthModifiers.edit().ChangeNeutralTerritoryHeal(delta);
    case TerritoryTypes::ENEMY_TERRITORY: return m_kHealthModifiers.edit().ChangeEnemyTerritoryHeal(delta);
    default: return;
    }
}

// Linux XP2 RVA 0x2c29400
bool Instance::RemoveAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, -1);
}

// Linux XP2 RVA 0x2c295a0
bool Instance::AddAbilityCount(GameCore::UnitAbilityTypes ability) {
    return ChangeAbilityCount(ability, 1);
}

// Linux XP2 RVA 0x2c23dc0
void Instance::Reset() {
    m_aiAbilitiesPossessed.edit().clear();
    m_aiAbilitiesPossessed.edit().resize(Definitions::GetUnitAbilityDefinitions().GetCount(), 0);
    m_abInvalidTerrainTypes.edit().clear();
    m_abInvalidTerrainTypes.edit().resize(Definitions::GetTerrainDefinitions().GetCount(), false);
    m_abIgnoreTerrainTypes.edit().clear();
    m_abIgnoreTerrainTypes.edit().resize(Definitions::GetTerrainDefinitions().GetCount(), false);
    m_abIgnoreFeatureTypes.edit().clear();
    m_abIgnoreFeatureTypes.edit().resize(Definitions::GetFeatureDefinitions().GetCount(), false);
    m_aiBonusPointsPerKill.edit().clear();
    m_aiBonusPointsPerKill.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
    m_aiBonusPointsPerKillStrength.edit().clear();
    m_aiBonusPointsPerKillStrength.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), 0);
    m_aiBypassWallsPromotionClass.edit().Clear();
    m_aiEnableWallAttackPromotionClass.edit().Clear();
    m_kArchaeology.edit().Reset();
    m_kEspionage.edit().Reset();
    m_kExperience.edit().Reset();
    m_kGreatPerson.edit().Reset();
    m_kReligion.edit().Reset();
    m_kRockBand.edit().Reset();
    m_kTrade.edit().Reset();
    m_kHero.edit().Reset();
    m_kOperationsDisabled.edit().Reset(false);
    for (const auto* kDef : Definitions::GetUnitOperation_XP2Definitions()) {
        const int eOperation = static_cast<int>(Definitions::GetUnitOperationDefinitions().FindIndex(kDef->GetOperationTypeHash()));
        if (eOperation < 0 || !m_kOperationsDisabled.get().IsValidIndex(eOperation)) continue;
        m_kOperationsDisabled.edit()[eOperation] = kDef->IsIsDisabled();
    }
}

// Linux XP2 RVA 0x2c26ab0
bool Instance::Initialize(const GameCore::Unit::InitializationParameters& kParams, bool bScratch) {
    m_aiController = ~0u;
    m_eMilitaryFormation = MilitaryFormationTypes::NO_MILITARY_FORMATION;
    Initialize(static_cast<UnitTypes>(kParams.m_eUnitTypeHash));
    const auto* unitReference = GetDefinition();
    if (unitReference) {
        m_eAIType = AI::UnitProduction::DefaultUnitAi(m_eTypeIndex.get());
        if (unitReference->GetCombat() > 0)
            m_eMilitaryFormation = MilitaryFormationTypes::STANDARD_MILITARY_FORMATION;
    }
    m_iDamage = 0;
    m_xMovesRemaining = FixedPoint(0);
    m_iAttacksRemaining = 0;
    m_iOperationTimer = 0;
    m_iFortifyTurns = 0;
    m_iUpgradeDiscount = 0;
    m_bAttackAfterMoving = false;
    m_iMoveAfterAttacking = 0;
    m_bNeedsMovementCompletion = false;
    m_bEligibleToHeal = false;
    m_bHasHiddenVisibility = false;
    m_bHiddenVisibilityForfeited = false;
    m_bNeedsAttention = false;
    m_bIgnoreResourceMaintenance = false;
    m_bIgnoreTerrainCost = false;
    m_bIgnoreZOC = false;
    m_bExertZOC = false;
    m_bCanSeeThroughFeatures = false;
    m_bCanSeeThroughTerrain = false;
    m_aiPlanner = nullptr;
    m_iBarbarianTribeIndex = -1;
    m_eBarbarianPlayerTarget = PlayerTypes::NO_PLAYER;
    m_iAirSlotModifier = 0;
    m_bDominantConquer = false;
    m_bIsLevied = kParams.m_StartsLevied;
    m_iEraStrengthModifier = 0;
    m_kHealthModifiers.edit().Reset();
    m_kHealthReligionModifiers.edit().Reset();
    m_kCombatModifers.edit().Reset();
    m_kMovementModifiers.edit().Reset();
    m_kSightModifiers.edit().Reset();
    m_kAttackRangeModifiers.edit().Reset();
    m_iAttacksRemaining = GetMaxNumAttacks();
    SetCanAttackAfterMoving(true);
    Reset();
    if (!unitReference) {
        m_kSightModifiers.edit().SetSightRange(3);
        m_xMovesRemaining = FixedPoint(2);
        return true;
    }
    m_kSightModifiers.edit().SetSightRange(unitReference->GetBaseSightRange());
    m_kAttackRangeModifiers.edit().m_iAttackRange = unitReference->GetRange();
    m_xMovesRemaining = FixedPoint(GetMaxMoves());
    m_iBuildCharges = unitReference->GetBuildCharges();
    m_iParkCharges = unitReference->GetParkCharges();
    m_iDisasterCharges.edit() = unitReference->GetDisasterCharges();
    m_kReligion.edit().Initialize(this);
    m_kRockBand.edit().Initialize(this);
    m_kHero.edit().Initialize(this);
    if (unitReference->IsExtractsArtifacts()) m_kArchaeology.edit().Initialize(this);
    if (unitReference->IsSpy()) m_kEspionage.edit().Initialize(this);
    m_bExertZOC = unitReference->IsZoneOfControl();
    const auto* mode = Definitions::GetUnit_MODEDefinitions().Find(unitReference->GetTypeHash());
    if (mode) m_iActionCharges = mode->GetActionCharges();
    SetInvalidTerrain(static_cast<TerrainTypes>(16));
    AddInitialAbilities();
    Context::Globals::EditPlayer(m_eOwner.get()).EditUnits().AssignBasePromotions(this);
    if (unitReference->GetInitialLevel() > 1 && !bScratch) {
        const int iNeededExperience = GetExperience().GetExperienceForNextLevel();
        EditExperience().ChangeExperience(iNeededExperience);
    }
    for (const auto* hero : Definitions::GetHeroClassDefinitions()) {
        if (hero->GetUnitTypeHash() == unitReference->GetTypeHash()) {
            const auto heroClass = static_cast<HeroClassTypes>(hero->GetCollectionIndex());
            EditHero().Set(heroClass);
            break;
        }
    }
    const int iInitLifespan = ::GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(m_eTypeIndex.get());
    if (iInitLifespan > 0) EditDynamicProperties().SetVariant(0xb16c65f9u, iInitLifespan);
    return true;
}

// Linux XP2 RVA 0x2c24f10
Instance::Instance()
    : m_aiController(AutoVariableString("m_aiController"), m_syncArchive),
      m_aiGoal(AutoVariableString("m_aiGoal"), m_syncArchive),
      m_bIsLevied(AutoVariableString("m_bIsLevied"), m_syncArchive, false, false),
      m_aiAbilitiesPossessed(AutoVariableString("m_aiAbilitiesPossessed"), m_syncArchive),
      m_abInvalidTerrainTypes(AutoVariableString("m_abInvalidTerrainTypes"), m_syncArchive),
      m_abIgnoreTerrainTypes(AutoVariableString("m_abIgnoreTerrainTypes"), m_syncArchive),
      m_abIgnoreFeatureTypes(AutoVariableString("m_abIgnoreFeatureTypes"), m_syncArchive),
      m_aiBonusPointsPerKill(AutoVariableString("m_aiBonusPointsPerKill"), m_syncArchive),
      m_aiBonusPointsPerKillStrength(AutoVariableString("m_aiBonusPointsPerKillStrength"), m_syncArchive),
      m_aiBypassWallsPromotionClass(AutoVariableString("m_aiBypassWallsPromotionClass"), m_syncArchive),
      m_aiEnableWallAttackPromotionClass(AutoVariableString("m_aiEnableWallAttackPromotionClass"), m_syncArchive),
      m_eMilitaryFormation(AutoVariableString("m_eMilitaryFormation"), m_syncArchive),
      m_iDamage(AutoVariableString("m_iDamage"), m_syncArchive, true),
      m_iFortifyTurns(AutoVariableString("m_iFortifyTurns"), m_syncArchive),
      m_xMovesRemaining(AutoVariableString("m_xMovesRemaining"), m_syncArchive),
      m_iAttacksRemaining(AutoVariableString("m_iAttacksRemaining"), m_syncArchive),
      m_iOperationTimer(AutoVariableString("m_iOperationTimer"), m_syncArchive),
      m_iBuildCharges(AutoVariableString("m_iBuildCharges"), m_syncArchive),
      m_iParkCharges(AutoVariableString("m_iParkCharges"), m_syncArchive),
      m_iActionCharges(AutoVariableString("m_iActionCharges"), m_syncArchive),
      m_iAirSlotModifier(AutoVariableString("m_iAirSlotModifier"), m_syncArchive),
      m_bDominantConquer(AutoVariableString("m_bDominantConquer"), m_syncArchive),
      m_iUpgradeDiscount(AutoVariableString("m_iUpgradeDiscount"), m_syncArchive),
      m_iDisasterCharges(AutoVariableString("m_iDisasterCharges"), m_syncArchive),
      m_iEraStrengthModifier(AutoVariableString("m_iEraStrengthModifier"), m_syncArchive),
      m_iBarbarianTribeIndex(AutoVariableString("m_iBarbarianTribeIndex"), m_syncArchive, -1, false),
      m_eBarbarianPlayerTarget(AutoVariableString("m_eBarbarianPlayerTarget"), m_syncArchive, PlayerTypes::NO_PLAYER, false),
      m_bAttackAfterMoving(AutoVariableString("m_bAttackAfterMoving"), m_syncArchive),
      m_iMoveAfterAttacking(AutoVariableString("m_iMoveAfterAttacking"), m_syncArchive),
      m_bIgnoreTerrainCost(AutoVariableString("m_bIgnoreTerrainCost"), m_syncArchive),
      m_bIgnoreZOC(AutoVariableString("m_bIgnoreZOC"), m_syncArchive),
      m_bExertZOC(AutoVariableString("m_bExertZOC"), m_syncArchive),
      m_bCanSeeThroughFeatures(AutoVariableString("m_bCanSeeThroughFeatures"), m_syncArchive),
      m_bCanSeeThroughTerrain(AutoVariableString("m_bCanSeeThroughTerrain"), m_syncArchive),
      m_bNeedsMovementCompletion(AutoVariableString("m_bNeedsMovementCompletion"), m_syncArchive),
      m_bEligibleToHeal(AutoVariableString("m_bEligibleToHeal"), m_syncArchive, false, true),
      m_bHasHiddenVisibility(AutoVariableString("m_bHasHiddenVisibility"), m_syncArchive),
      m_bHiddenVisibilityForfeited(AutoVariableString("m_bHiddenVisibilityForfeited"), m_syncArchive),
      m_bNeedsAttention(AutoVariableString("m_bNeedsAttention"), m_syncArchive),
      m_bIgnoreResourceMaintenance(AutoVariableString("m_bIgnoreResourceMaintenance"), m_syncArchive),
      m_kHealthModifiers(AutoVariableString("m_kHealthModifiers"), m_syncArchive),
      m_kHealthReligionModifiers(AutoVariableString("m_kHealthReligionModifiers"), m_syncArchive),
      m_kCombatModifers(AutoVariableString("m_kCombatModifers"), m_syncArchive),
      m_kMovementModifiers(AutoVariableString("m_kMovementModifiers"), m_syncArchive),
      m_kSightModifiers(AutoVariableString("m_kSightModifiers"), m_syncArchive),
      m_kAttackRangeModifiers(AutoVariableString("m_kAttackRangeModifiers"), m_syncArchive),
      m_kArchaeology(AutoVariableString("m_kArchaeology"), m_syncArchive),
      m_kEspionage(AutoVariableString("m_kEspionage"), m_syncArchive),
      m_kExperience(AutoVariableString("m_kExperience"), m_syncArchive),
      m_kGreatPerson(AutoVariableString("m_kGreatPerson"), m_syncArchive),
      m_kReligion(AutoVariableString("m_kReligion"), m_syncArchive),
      m_kRockBand(AutoVariableString("m_kRockBand"), m_syncArchive),
      m_kTrade(AutoVariableString("m_kTrade"), m_syncArchive),
      m_kSightPlots(AutoVariableString("m_kSightPlots"), m_syncArchive),
      m_formationID(AutoVariableString("m_formationID"), m_syncArchive),
      m_pkFormation(nullptr),
      m_aiPlanner(nullptr),
      m_kOperationsDisabled(AutoVariableString("m_kOperationsDisabled"), m_syncArchive),
      m_kOperations(AutoVariableString("m_kOperations"), m_syncArchive),
      m_kHero(),
      m_ModifierObject() {
    m_kArchaeology.edit().Initialize(this);
    m_kEspionage.edit().Initialize(this);
    m_kExperience.edit().Initialize(this);
    m_kGreatPerson.edit().Initialize(this);
    m_kTrade.edit().Initialize(this);
    m_kReligion.edit().Initialize(this);
    m_kRockBand.edit().Initialize(this);
    m_kHero.edit().Initialize(this);
    m_formationID.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(this, &Instance::OnFormationIDChanged));
    m_syncArchive.getHeader().SetPriority(1);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2c263c0
void Instance::OnFormationIDChanged(FAutoVariableBase*) {
    m_pkFormation = Context::Globals::GetPlayer(m_eOwner.get()).GetFormations().Find(m_formationID.get());
}

// Linux XP2 RVA 0x2c263f0
// Linux XP2 RVA 0x2c26a70
Instance::~Instance() {
    SetModifierObject(nullptr);
    if (auto* gameEffects = Context::Globals::GetGame()->GetGameEffects()) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoUnitReferences(this);
    }
}

// Linux XP2 RVA 0x2c27140
int Instance::GetMaxNumAttacks() const {
    int iNumAttacks = Context::Globals::GetParameters()->COMBAT_MAX_NUM_ATTACKS();
    int iAttackCount = iNumAttacks;
    if (iAttackCount == 0) iAttackCount = 1;
    return m_kCombatModifers.get().GetBonusAttacks() + iAttackCount;
}

// Linux XP2 RVA 0x2c27360
bool Instance::IsBusy() const {
    return GetOperationTimer() > 0;
}

// Linux XP2 RVA 0x2c27440
void Instance::SetMilitaryFormation(GameCore::MilitaryFormationTypes eMilitaryFormation) {
    if (m_eMilitaryFormation != eMilitaryFormation) {
        m_eMilitaryFormation = eMilitaryFormation;
        GameCore::Game::Instance* game = Context::Globals::GetGame();
        if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(1)) {
            Reporting::Event::Send(0x577efb25u, GetComponentID());
            game->GetSignals().OnUnitCorpsFormed.Dispatch(this);
        } else if (eMilitaryFormation == static_cast<GameCore::MilitaryFormationTypes>(2)) {
            Reporting::Event::Send(0x1c3f4eb5u, GetComponentID());
            game->GetSignals().OnUnitArmyFormed.Dispatch(this);
        }
    }
}

// Linux XP2 RVA 0x2c273d0
bool Instance::CanBeLevied(GameCore::PlayerTypes subjectPlayer) const {
    if (GetOriginalOwner() == subjectPlayer && !IsDelayedDeath()) {
        if (IsCombat()) return true;
        if (GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27520
void Instance::SetDamage(int iNewValue) {
    const int iOldValue = m_iDamage.get();
    const int iMaxDamage = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    m_iDamage = GameCore::Utilities::Range(iNewValue, 0, iMaxDamage);
    if (iOldValue != m_iDamage.get()) {
        Reporting::Event::Send(0xf8a5ab14u, GetComponentID(), m_iDamage.get(), iOldValue, GetMaxDamage());
    }
    if (m_iDamage.get() <= 0 && HasPendingOperations()) {
        const auto& queue = GetOperationQueue();
        if (queue.Front()->eOperation == GameCore::Unit::Operations::Heal::GetOperationType()) {
            GameCore::Unit::Operations::Manager::Edit().Clear(this);
        }
    }
}

// Linux XP2 RVA 0x2c27630
void Instance::ChangeDamage(int iChange) {
    SetDamage(m_iDamage.get() + iChange);
}

// Linux XP2 RVA 0x2c27f70
void Instance::SetProcessedTurn(bool bNewValue) {
    if (m_bProcessedTurn != bNewValue) {
        m_bProcessedTurn = bNewValue;
        if (m_bProcessedTurn.get()) {
            Reporting::Event::Send(0xd70ba51fu, GetComponentID());
        }
    }
}

// Linux XP2 RVA 0x2c276c0
void Instance::ChangeTerritoryHealingReligion(GameCore::TerritoryTypes eTerritory, int iChange) {
    switch (eTerritory) {
    case TerritoryTypes::ALL_TERRITORIES:
        return m_kHealthReligionModifiers.edit().ChangeUniversalHealingReligion(iChange);
    case TerritoryTypes::FRIENDLY_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeFriendlyTerritoryHealReligion(iChange);
    case TerritoryTypes::NEUTRAL_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeNeutralTerritoryHealReligion(iChange);
    case TerritoryTypes::ENEMY_TERRITORY:
        return m_kHealthReligionModifiers.edit().ChangeEnemyTerritoryHealReligion(iChange);
    default:
        return;
    }
}

// Linux XP2 RVA 0x2c27740
GameCore::FixedPoint Instance::GetMovementMovesRemaining() const {
    if (MovementDisabledThisTurn()) return GameCore::FixedPoint(0);
    return m_xMovesRemaining.get();
}

// Linux XP2 RVA 0x2c277a0
GameCore::FixedPoint Instance::GetFormationMovesRemaining() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetMovesRemaining();
    return GameCore::FixedPoint(-1);
}

// Linux XP2 RVA 0x2c277d0
int Instance::GetFormationMaxMoves() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetMaxMoves();
    return -1;
}

// Linux XP2 RVA 0x2c27930
bool Instance::CanMove() const {
    return GetMovesRemaining() > GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2c27970
bool Instance::HasAttacked() const {
    return m_iAttacksRemaining.get() < GetMaxNumAttacks();
}

// Linux XP2 RVA 0x2c27d40
void Instance::FinishMoves() {
    if (m_xMovesRemaining.get() != FixedPoint(0)) {
        if (auto* formation = EditFormation()) {
            m_xMovesRemaining = FixedPoint(0);
            m_bNeedsAttention = false;
            Reporting::Event::Send(0xc50d66d6u, GetComponentID(), m_xMovesRemaining.get());
            Reporting::Event::Send(0xe992f3cdu, GetComponentID());
            formation->SyncMovesRemaining();
        }
    }
}

// Linux XP2 RVA 0x2c27c30
bool Instance::GetInvalidTerrain(GameCore::TerrainTypes eTerrain) const {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain == static_cast<GameCore::TerrainTypes>(-1) || size <= static_cast<int>(eTerrain)) return false;
    return m_abInvalidTerrainTypes.get()[static_cast<std::size_t>(eTerrain)];
}

// Linux XP2 RVA 0x2c27c70
void Instance::RemoveInvalidTerrain(GameCore::TerrainTypes eTerrain) {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain != static_cast<GameCore::TerrainTypes>(-1) && size > static_cast<int>(eTerrain)) {
        m_abInvalidTerrainTypes.edit()[static_cast<std::size_t>(eTerrain)] = false;
    }
}

// Linux XP2 RVA 0x2c27cc0
bool Instance::GetIgnoreTerrain(GameCore::TerrainTypes eTerrain) const {
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    if (eTerrain == static_cast<GameCore::TerrainTypes>(-1) || size <= static_cast<int>(eTerrain)) return false;
    return m_abIgnoreTerrainTypes.get()[static_cast<std::size_t>(eTerrain)];
}

// Linux XP2 RVA 0x2c27d00
bool Instance::GetIgnoreFeature(GameCore::FeatureTypes eFeature) const {
    const int size = static_cast<int>(m_abIgnoreFeatureTypes.get().size());
    if (eFeature == static_cast<GameCore::FeatureTypes>(-1) || size <= static_cast<int>(eFeature)) return false;
    return m_abIgnoreFeatureTypes.get()[static_cast<std::size_t>(eFeature)];
}

// Linux XP2 RVA 0x2c27e40
bool Instance::ChangeAttacksRemaining(int iDelta) {
    const int iOldValue = m_iAttacksRemaining.get();
    int iNewAttacksRemaining = iOldValue + iDelta;
    if (iNewAttacksRemaining < 0) iNewAttacksRemaining = 0;
    if (iNewAttacksRemaining != iOldValue) {
        m_iAttacksRemaining = iNewAttacksRemaining;
        Reporting::Event::Send(0x35597c21u, GetComponentID(), m_iAttacksRemaining.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27eb0
void Instance::SetAttacksRemaining(int iNewAttacksRemaining) {
    if (iNewAttacksRemaining == m_iAttacksRemaining.get()) return;
    m_iAttacksRemaining = iNewAttacksRemaining;
    Reporting::Event::Send(0x35597c21u, GetComponentID(), m_iAttacksRemaining.get());
}

// Linux XP2 RVA 0x2c27180
int Instance::GetMaxMoves() const {
    int iMovement = GetBaseMoves(static_cast<GameCore::DomainTypes>(-1));
    iMovement += m_kMovementModifiers.get().GetExtraMoves();
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    iMovement += kPlayer.GetDiplomacy().GetCurrentDiplomaticMovementModifier();
    const GameCore::Map::Plot::Instance* pkPlot = GetPlot();
    if (pkPlot) {
        if (!IsEmbarked() && pkPlot->GetMovementCost() == 1) {
            iMovement += m_kMovementModifiers.get().GetClearTerrainStartMovement();
        }
        const auto eTerritory = Rules::Movement::Get().GetDiplomaticTerritory(m_eOwner.get(), pkPlot);
        if (eTerritory == TerritoryTypes::FRIENDLY_TERRITORY) {
            iMovement += m_kMovementModifiers.get().GetFriendlyTerritoryStartMovement();
        } else if (Rules::Movement::Get().GetDiplomaticTerritory(m_eOwner.get(), pkPlot) == TerritoryTypes::ENEMY_TERRITORY) {
            iMovement += m_kMovementModifiers.get().GetEnemyTerritoryStartMovement();
        }
    }
    return iMovement;
}

// Linux XP2 RVA 0x2c27a90
bool Instance::CanEmbark() const {
    if (GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) return false;
    if (Context::Globals::GetPlayer(GetOwner()).GetUnits().CanEmbark(GetType())) return true;
    if (GetOriginalOwner() == GetOwner()) return false;
    if (!Player::Manager::GetInstance().IsValid(GetOriginalOwner())) return false;
    return Context::Globals::GetPlayer(GetOriginalOwner()).GetUnits().CanEmbark(GetType());
}

// Linux XP2 RVA 0x2c27b50
bool Instance::HasMoved() const {
    const GameCore::FixedPoint xMaxMoves(GetMaxMoves());
    return GetMovesRemaining() < xMaxMoves;
}

// Linux XP2 RVA 0x2c281e0
int Instance::GetFormationUnitCount() const {
    const auto* pkFormation = GetFormation();
    if (pkFormation) return pkFormation->GetUnitCount();
    return -1;
}

// Linux XP2 RVA 0x2c28320
bool Instance::IsReadyToAutomate() const {
    return CanMove() && !HasPendingOperations();
}

// Linux XP2 RVA 0x2c28340
void Instance::SetFormation(GameCore::Formation::Instance* newFormation) {
    m_pkFormation = newFormation;
    if (newFormation) {
        m_formationID = newFormation->GetID();
    } else {
        m_formationID = INVALID_ID;
    }
}

// Linux XP2 RVA 0x2c280f0
bool Instance::CanCyclePast() const {
    if (!GetLocation().IsValid() || IsDelayedDeath() || !GetFormation()) return true;
    if (NeedsAttention() || HasAdjacentMove()) return false;
    if (GameCore::Unit::Commands::Manager::Edit().HoldCycling(this)) return false;
    return !GameCore::Unit::Operations::Manager::Edit().HoldCycling(this);
}

// Linux XP2 RVA 0x2c27ff0
bool Instance::IsReadyToSelect() const {
    if (!IsReadyToMove() || IsAutomated()) return false;
    return !CanCyclePast();
}

// Linux XP2 RVA 0x2c289f0
int Instance::GetRange() const {
    return m_kAttackRangeModifiers.get().m_iAttackRange;
}

// Linux XP2 RVA 0x2c28da0
bool Instance::IsFortifyable() const {
    return IsEverFortifyable();
}

// Linux XP2 RVA 0x2c28df0
bool Instance::NoDefensiveBonus() const {
    return GetDomain() == GameCore::DomainTypes::DOMAIN_SEA;
}

// Linux XP2 RVA 0x2c28e10
bool Instance::ExertsZOC() const {
    if (IsEmbarked()) return false;
    return m_bExertZOC.get();
}

// Linux XP2 RVA 0x2c28e30
bool Instance::HasMovedIntoZOC() const {
    if (!m_pkFormation) return false;
    return m_pkFormation->HasMovedIntoZOC();
}

// Linux XP2 RVA 0x2c29020
void Instance::SetFortifyTurns(int iTurns) {
    m_iFortifyTurns = iTurns >= 0 ? iTurns : 0;
}

// Linux XP2 RVA 0x2c29090
int Instance::GetBonusPointsPerKill(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKill.get();
    int pointsPerKill = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKill = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKill;
}

// Linux XP2 RVA 0x2c291b0
int Instance::GetAirSlots() const {
    const GameCore::Definition::Unit* pUnitDef = GetDefinition();
    if (pUnitDef) return pUnitDef->GetAirSlots() + m_iAirSlotModifier.get();
    return 0;
}

// Linux XP2 RVA 0x2c293b0
bool Instance::HasAbility(GameCore::UnitAbilityTypes eAbility) const {
    const int index = static_cast<int>(Types::GetIndex(eAbility));
    const int size = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    if (index == -1 || index >= size) return false;
    return m_aiAbilitiesPossessed.get()[static_cast<std::size_t>(index)] > 0;
}

// Linux XP2 RVA 0x2c29680
bool Instance::HasBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const auto* pDefinition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (pDefinition) return m_aiBypassWallsPromotionClass.get().Find(pDefinition->GetTypeHash());
    return false;
}

// Linux XP2 RVA 0x2c296d0
bool Instance::HasAnyBypassWallsPromotionClass() const {
    return !m_aiBypassWallsPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c29770
bool Instance::HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const auto* pDefinition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (pDefinition) return m_aiEnableWallAttackPromotionClass.get().Find(pDefinition->GetTypeHash());
    return false;
}

// Linux XP2 RVA 0x2c297c0
bool Instance::HasAnyEnableWallAttackPromotionClass() const {
    return !m_aiEnableWallAttackPromotionClass.get().Empty();
}

// Linux XP2 RVA 0x2c297e0
bool Instance::IsOperationDisabled(GameCore::UnitOperationTypes eOperation) const {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (m_kOperationsDisabled.get().IsValidIndex(index)) return m_kOperationsDisabled.get()[index];
    return false;
}

// Linux XP2 RVA 0x2c29830
void Instance::SetOperationDisabled(GameCore::UnitOperationTypes eOperation, bool newValue) {
    const int index = Definitions::GetUnitOperationDefinitions().FindIndex(static_cast<uint>(eOperation));
    if (!m_kOperationsDisabled.get().IsValidIndex(index)) return;
    m_kOperationsDisabled.edit()[index] = newValue;
}

// Linux XP2 RVA 0x2c28ae0
void Instance::ChangeBuildCharges(int iChange) {
    const int iOldCharges = m_iBuildCharges.get();
    m_iBuildCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iBuildCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28b70
void Instance::ChangeParkCharges(int iChange) {
    const int iOldCharges = m_iParkCharges.get();
    m_iParkCharges = Platform::Max<int>(0, iOldCharges + iChange);
    if (iChange != 0) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iParkCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28450
GameCore::EraTypes Instance::GetEra() const {
    GameCore::EraTypes eEra = EraTypes::NO_ERA;
    const GameCore::Definition::Unit* const pUnitInfo = GetDefinition();
    if (pUnitInfo) {
        int iChronology = INT_MIN;
        if (const auto* pTechInfo = pUnitInfo->GetPrereqTechReference()) {
            if (const auto* pEraInfo = pTechInfo->GetEraReference()) {
                if (pEraInfo->GetChronologyIndex() != INT_MIN) {
                    iChronology = pEraInfo->GetChronologyIndex();
                    eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
                }
            }
        }
        if (const auto* pCivicInfo = pUnitInfo->GetPrereqCivicReference()) {
            if (const auto* pEraInfo = pCivicInfo->GetEraReference()) {
                if (pEraInfo->GetChronologyIndex() > iChronology) {
                    iChronology = pEraInfo->GetChronologyIndex();
                    eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
                }
            }
        }
        if (eEra == EraTypes::NO_ERA) {
            const GameCore::Tag::Repository* tags = Context::Globals::GetTags();
            if (tags->HasTag(pUnitInfo->GetTypeHash(), "CLASS_ALL_ERAS")) {
                const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
                const auto ePlayerEra = kPlayer.GetEra();
                eEra = ePlayerEra;
            }
            if (eEra == EraTypes::NO_ERA) {
                iChronology = INT_MAX;
                for (auto* const pEraInfo : Definitions::GetEraDefinitions()) {
                    if (pEraInfo && pEraInfo->GetChronologyIndex() < iChronology) {
                        iChronology = pEraInfo->GetChronologyIndex();
                        eEra = static_cast<GameCore::EraTypes>(pEraInfo->GetCollectionIndex());
                    }
                }
            }
        }
    }
    return eEra;
}

// Linux XP2 RVA 0x2c26a90
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2c26aa0
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2c26a20
void Instance::SetModifierObject(GameEffects::ModifierObjectReference o) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(o);
}

// Linux XP2 RVA 0x2c29b40
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x2c27420
bool Instance::IsBarbarian() const {
    return Context::Globals::GetPlayer(m_eOwner.get()).IsBarbarian();
}

// Linux XP2 RVA 0x2c283a0
int Instance::GetFormationID() const {
    const auto* formation = GetFormation();
    return formation ? static_cast<int>(formation->GetID()) : -1;
}

// Linux XP2 RVA 0x2c28a00
void Instance::ChangeAttackRange(int iDelta) {
    m_kAttackRangeModifiers.edit().ChangeAttackRange(iDelta);
}

// Linux XP2 RVA 0x2c295b0
int Instance::GetAbilityCount(UnitAbilityTypes eAbility) const {
    const int index = static_cast<int>(Types::GetIndex(eAbility));
    if (index == -1 || index >= static_cast<int>(m_aiAbilitiesPossessed.get().size())) return 0;
    return m_aiAbilitiesPossessed.get()[index];
}

// Linux XP2 RVA 0x2c27390
void Instance::SetLevied(bool bLevied) {
    m_bIsLevied = bLevied;
    Context::Globals::GetGame()->GetSignals().OnUnitLevied.Dispatch(this);
}

// Linux XP2 RVA 0x2c28c90
void Instance::ChangeDisasterCharges(int iChange) {
    const int previous = m_iDisasterCharges.get();
    m_iDisasterCharges = Platform::Max<int>(0, previous + iChange);
    if (iChange) {
        Reporting::Event::Send(0xb2176dc4u, GetComponentID(), m_iDisasterCharges.get(), previous);
    }
}

// Linux XP2 RVA 0x2c28e50
void Instance::ChangeSightRange(int iRangeDelta) {
    if (!iRangeDelta) return;
    const int range = m_kSightModifiers.get().GetSightRange() + iRangeDelta;
    if (range < 0) return;
    const bool valid = GetLocation().IsValid();
    m_kSightModifiers.edit().SetSightRange(range);
    if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
}

// Linux XP2 RVA 0x2c28ed0
void Instance::SetSeeHiddenType(HiddenVisibilityTypes eHiddenVisibilityType) {
    if (GetSightModifiers().GetSeeHiddenType() == eHiddenVisibilityType) return;
    const bool valid = GetLocation().IsValid();
    m_kSightModifiers.edit().SetSeeHiddenType(eHiddenVisibilityType);
    if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
}

// Linux XP2 RVA 0x2c28f40
void Instance::SetCanSeeThroughFeatures(bool bCanSee) {
    if (m_bCanSeeThroughFeatures != bCanSee) {
        const bool valid = GetLocation().IsValid();
        m_bCanSeeThroughFeatures = bCanSee;
        if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
    }
}

// Linux XP2 RVA 0x2c28fb0
void Instance::SetCanSeeThroughTerrain(bool bCanSee) {
    if (m_bCanSeeThroughTerrain != bCanSee) {
        const bool valid = GetLocation().IsValid();
        m_bCanSeeThroughTerrain = bCanSee;
        if (valid) Sight::Manager::UpdateMap(this, GetLocation(), true);
    }
}

// Linux XP2 RVA 0x2c290d0
void Instance::ChangeBonusPointsPerKill(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKill.get().size())) {
        m_aiBonusPointsPerKill.edit()[index] += iChange;
    }
}

// Linux XP2 RVA 0x2c283c0
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    const auto& formations = Context::Globals::GetPlayer(m_eOwner.get()).GetFormations();
    if (auto* formation = formations.Find(m_formationID.get())) SetFormation(formation);
    else m_formationID = INVALID_ID;
}

// Linux XP2 RVA 0x2c28d20
const char* Instance::GetName() const {
    const auto* definition = GetDefinition();
    if (definition) {
        if (IsGreatPerson()) {
            if (const auto* individual = GetGreatPerson().GetIndividualDefinition()) return individual->GetName();
        }
        const char* veteran = GetExperience().GetVeteranName().c_str();
        return *veteran ? veteran : definition->GetName();
    }
    return "Unknown Unit";
}

// Linux XP2 RVA 0x2c291e0
bool Instance::CanHaveAbility(GameCore::UnitAbilityTypes eAbility) const {
    const GameCore::Definition::Unit*const pkDefinition = GetDefinition();
    if (pkDefinition) {
        const int iAbility = static_cast<int>(Types::GetIndex(eAbility));
        if (iAbility == -1) return false;
        const auto*const pkAbility = Definitions::GetUnitAbilityDefinitions().At(iAbility);
        if (pkAbility) {
            const char* pUnitTypeName = pkDefinition->GetTypeName();
            const uint abilityType = pkAbility->GetTypeHash();
            const auto* const pkTags = Context::Globals::GetTags();
            if (pkTags->HasTag(abilityType, "CLASS_ALL_UNITS")) return true;
            if (pkTags->HasTag(abilityType, "CLASS_ALL_COMBAT_UNITS") &&
                (pkDefinition->GetCombat() > 0 || pkDefinition->GetRangedCombat() > 0 ||
                 pkDefinition->GetBombard() > 0)) return true;

            auto unitTags = pkTags->GetTypeTags(pUnitTypeName);
            for (auto itr = unitTags.begin(); itr != unitTags.end(); ++itr) {
                if (pkTags->HasTag(abilityType, *itr)) return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2c29320
Instance::UnitAbilitiesTypesVector Instance::GetAbilities() const {
    UnitAbilitiesTypesVector abilities;
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    for (int i = 0; i < iSize; ++i) {
        const auto eAbility = static_cast<GameCore::UnitAbilityTypes>(i);
        if (m_aiAbilitiesPossessed.get()[i] > 0) {
            abilities.push_back(eAbility);
        }
    }
    return abilities;
}

// Linux XP2 RVA 0x2c27260
void Instance::AddInitialAbilities() {
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    for (int i = 0; i < iSize; ++i) {
        const auto*const pkAbilityInfo = Definitions::GetUnitAbilityDefinitions().At(i);
        const GameCore::UnitAbilityTypes eAbility = static_cast<GameCore::UnitAbilityTypes>(pkAbilityInfo->GetCollectionIndex());
        const auto*const pkAbilityDefinition = Definitions::GetUnitAbilityDefinitions().At(static_cast<uint>(eAbility));
        if (!CanHaveAbility(eAbility) || pkAbilityDefinition->IsInactive()) continue;
        const bool before = HasAbility(eAbility);
        ++m_aiAbilitiesPossessed.edit()[static_cast<std::size_t>(eAbility)];
        const bool after = HasAbility(eAbility);
        if (before != after) {
            if (auto* pGame = Context::Globals::GetGame()) {
                pGame->GetSignals().OnUnitAbilityEarned.Dispatch(this, eAbility);
            }
        }
    }
}

// Linux XP2 RVA 0x2c29410
bool Instance::ChangeAbilityCount(UnitAbilityTypes eAbility, int iDelta) {
    const int iSize = static_cast<int>(m_aiAbilitiesPossessed.get().size());
    const auto ability = Types::GetIndex(eAbility);
    const int iIndex = static_cast<int>(ability);
    if (iIndex == -1 || iDelta == 0 || iIndex >= iSize) return false;
    int iCount = m_aiAbilitiesPossessed.get()[iIndex];
    bool bGainingAbility = false;
    bool bLosingAbility = false;
    if (iDelta != 0 && iCount == 0) {
        bGainingAbility = true;
        if (!CanHaveAbility(ability)) return false;
    } else {
        bLosingAbility = iCount > 0 && iCount + iDelta <= 0;
    }
    iCount += iDelta;
    if (iCount < 0) iCount = 0;
    m_aiAbilitiesPossessed.edit()[iIndex] = iCount;
    if (bLosingAbility) {
        if (auto* pGame = Context::Globals::GetGame()) {
            auto& abilityRevokedEvent = pGame->GetSignals().OnUnitAbilityRevoked;
            abilityRevokedEvent.Dispatch(this, ability);
            Reporting::Event::Send(0x7274f04bu, GetComponentID(), iIndex);
        }
    } else if (bGainingAbility) {
        if (auto* pGame = Context::Globals::GetGame()) {
            auto& abilityEarnedEvent = pGame->GetSignals().OnUnitAbilityEarned;
            abilityEarnedEvent.Dispatch(this, ability);
            Reporting::Event::Send(0xa96df790u, GetComponentID(), iIndex);
        }
    }
    return true;
}

// Linux XP2 RVA 0x2c240f0
void Instance::AddBypassWallsPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    auto& classes = m_aiBypassWallsPromotionClass.edit();
    classes.Reserve(1);
    const auto entry = classes.Emplace(definition->GetTypeHash(), 1);
    if (!entry.bAdded) ++*entry.pOut;
}

// Linux XP2 RVA 0x2c29600
void Instance::RemoveBypassWallsPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    const auto hash = definition->GetTypeHash();
    auto& classes = m_aiBypassWallsPromotionClass.edit();
    if (classes.Empty()) return;
    unsigned char* count = nullptr;
    if (classes.Find(hash, &count)) {
        --*count;
        if (*count == 0) classes.Erase(hash);
    }
}

// Linux XP2 RVA 0x2c24160
void Instance::AddEnableWallAttackPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    auto& classes = m_aiEnableWallAttackPromotionClass.edit();
    classes.Reserve(1);
    const auto entry = classes.Emplace(definition->GetTypeHash(), 1);
    if (!entry.bAdded) ++*entry.pOut;
}

// Linux XP2 RVA 0x2c296f0
void Instance::RemoveEnableWallAttackPromotionClass(UnitPromotionClassTypes ePromotionClass) {
    const auto* definition = Definitions::GetUnitPromotionClassDefinitions().Find(static_cast<uint>(ePromotionClass));
    if (!definition) return;
    const auto hash = definition->GetTypeHash();
    auto& classes = m_aiEnableWallAttackPromotionClass.edit();
    if (classes.Empty()) return;
    unsigned char* count = nullptr;
    if (classes.Find(hash, &count)) {
        --*count;
        if (*count == 0) classes.Erase(hash);
    }
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c27600
int GameCore::Unit::Instance::GetMaxDamage() const {
    const Data::TypedVariant* pkValue = GetDynamicProperties().FindVariant(0x7d3fc711u);
    if (!pkValue) return GameCore::Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    return *pkValue;
}

// Linux XP2 RVA 0x2c299b0
bool GameCore::Unit::Instance::RestoreVisibility() {
    if (IsDead() || IsDelayedDeath() || !GetLocation().IsValid()) return true;
    const int iRevealedState = static_cast<int>(GameCore::Context::Globals::GetLocalPlayerVisibility().GetRevealedState(this));
    if (iRevealedState) {
        GameCore::Reporting::Event::Send(0xc1300ee7u, GetComponentID(), iRevealedState);
    }
    if (m_iDamage.get() != 0) {
        GameCore::Reporting::Event::Send(0xf8a5ab14u, GetComponentID(), m_iDamage.get(), 0, GetMaxDamage());
    }
    const int iCharges = GetBuildCharges() > GetReligion().GetSpreadCharges()
                             ? GetBuildCharges()
                             : GetReligion().GetSpreadCharges();
    if (iCharges) {
        GameCore::Reporting::Event::Send(0xb2176dc4u, GetComponentID(), iCharges, 0);
    }
    if (GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE) {
        GameCore::Reporting::Event::Send(0xe23b112du, GetComponentID(), static_cast<int>(GetActivityType()));
    }
    return true;
}

// Linux XP2 RVA 0x2c29880
bool GameCore::Unit::Instance::RestoreVisualState() {
    if (!IsDead() && !IsDelayedDeath() && GetLocation().IsValid()) {
        Context::Globals::GetLocalPlayerVisibility().GetRevealedState(this);
        Reporting::Event::Send(0xb8515a41u,
                               Reporting::Value(0xf0548bb7u, GetComponentID()),
                               Reporting::Value(0x8c468e3cu, GetLocation()),
                               Reporting::Value(0xd6fcf3e4u, GetLocationLayer()));
        RestoreVisibility();
    }
    return true;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Unit {

void Instance::SetCanMoveAfterAttacking(int delta) {
    m_iMoveAfterAttacking += delta;
    if (m_iMoveAfterAttacking.get() < 0) m_iMoveAfterAttacking = 0;
}

int Instance::GetBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    const auto& points = m_aiBonusPointsPerKillStrength.get();
    int pointsPerKillStrength = 0;
    if (index >= 0 && index < static_cast<int>(points.size())) {
        pointsPerKillStrength = points[static_cast<std::size_t>(index)];
    }
    return pointsPerKillStrength;
}

void Instance::ChangeBonusPointsPerKillStrength(GreatPersonClassTypes eClass, int iChange) {
    const int index = static_cast<int>(eClass);
    if (index >= 0 && index < static_cast<int>(m_aiBonusPointsPerKillStrength.get().size())) {
        m_aiBonusPointsPerKillStrength.edit()[index] += iChange;
    }
}

} // namespace GameCore::Unit

namespace Serialization {

// Linux XP2 RVA 0x2c24230
IStream& operator>>(IStream& stream, GameCore::Unit::HealthModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraEnemyHeal;
    stream >> value.m_iExtraNeutralHeal;
    stream >> value.m_iExtraFriendlyHeal;
    ReadVersioned(stream, value.m_bCanHealAfterAction, version, 2, false);
    return stream;
}

} // namespace Serialization

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c277f0
bool Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = m_xMovesRemaining.get() + xDelta;
    if (xNewMovesRemaining < GameCore::FixedPoint(0)) xNewMovesRemaining = 0;
    if (m_xMovesRemaining != xNewMovesRemaining) {
        m_xMovesRemaining = xNewMovesRemaining;
        Reporting::Event::Send(0xc50d66d6u, GetComponentID(), m_xMovesRemaining.get());
        if (m_xMovesRemaining.get() == GameCore::FixedPoint(0)) {
            Reporting::Event::Send(0xe992f3cdu, GetComponentID());
        }
        if (EditFormation()) EditFormation()->SyncMovesRemaining();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27990
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    const GameCore::Definition::Unit* const pkDefinition = GetDefinition();
    if (pkDefinition) {
        const DomainTypes eUnitsBaseDomain = GetDomain();
        if ((eMovementDomain == DomainTypes::DOMAIN_SEA && CanEmbark()) ||
            (eMovementDomain == DomainTypes::NO_DOMAIN && eUnitsBaseDomain != DomainTypes::DOMAIN_AIR && IsEmbarked())) {
            if (GetCombatModifiers().CanFightWhileEmbarked()) return pkDefinition->GetBaseMoves();
            const int iEmbarkedMovement = Context::Globals::GetParameters()->MOVEMENT_WHILE_EMBARKED_BASE();
            const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
            return iEmbarkedMovement + kPlayer.GetUnits().GetEmbarkedMovementModifier();
        }
        if (eMovementDomain == eUnitsBaseDomain || eMovementDomain == DomainTypes::NO_DOMAIN)
            return pkDefinition->GetBaseMoves();
        if (eUnitsBaseDomain == DomainTypes::DOMAIN_HOVER || eUnitsBaseDomain == DomainTypes::DOMAIN_AIR)
            return pkDefinition->GetBaseMoves();
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2c27f20
bool Instance::GetCanAttackAfterMoving() const {
    if (!m_bAttackAfterMoving.get()) {
        const GameCore::Definition::Unit* pUnitDef = GetDefinition();
        if (pUnitDef && GetMaxMoves() > pUnitDef->GetBaseMoves()) return true;
    }
    return m_bAttackAfterMoving.get();
}

// Linux XP2 RVA 0x2c28020
bool Instance::IsReadyToMove() const {
    if (!IsFormationMemberReadyToMove(this)) return false;
    if (GetFormationUnitCount() < 2) return true;
    const GameCore::Formation::Instance* pkFormation = GetFormation();
    const GameCore::Player::Units& pkUnits = Context::Globals::GetPlayer(pkFormation->GetOwner()).GetUnits();
    for (uint i = 0; i < pkFormation->GetUnitCount(); ++i) {
        const uint formationID = pkFormation->GetUnitID(i);
        if (formationID == GetID()) continue;
        GameCore::Unit::Instance* formationUnit = pkUnits.Find(formationID);
        if (formationUnit && !IsFormationMemberReadyToMove(formationUnit)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c28200
bool Instance::HasAdjacentMove() const {
    const GameCore::FixedPoint xMovesRemaining = GetMovesRemaining();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Instance* map = Context::Globals::GetMap();
        const auto* pkAdjacentPlot = map->GetAdjacentPlot(GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        // Allow attacks, but require the requested plot itself to be valid.
        if (pkAdjacentPlot && pkAdjacentPlot->GetLocation().IsValid() &&
            Placement::IsValidLocation(this, pkAdjacentPlot->GetLocation(), 1u, nullptr, INT_MAX, {}) == 1) {
            if (!HasMoved() || pkAdjacentPlot->GetMovementCost() <= xMovesRemaining.AsInt()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c28a70
void Instance::SetEmbarked(bool bValue) {
    if (bValue == m_bEmbarked.get()) return;
    m_bEmbarked = bValue;
    Reporting::Event::Send(0x84c1fdd6u, GetComponentID(), m_bEmbarked.get());
}

// Linux XP2 RVA 0x2c285d0
int Instance::GetCombat(bool bIgnoreEmbarked) const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iCombatStrength = 0;
    if (pkDefinition) iCombatStrength = pkDefinition->GetCombat();
    if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) {
        if (Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxMeleeStrengthTrained() > iCombatStrength) {
            iCombatStrength = Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxMeleeStrengthTrained();
        }
    }
    if (!bIgnoreEmbarked && IsEmbarked() && !GetCombatModifiers().CanFightWhileEmbarked() &&
        GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
        GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT && !GetHero().IsHero()) {
        const GameCore::EraTypes ePlayerEra = Context::Globals::GetPlayer(GetOwner()).GetEra();
        if (ePlayerEra != static_cast<GameCore::EraTypes>(-1)) {
            iCombatStrength = Definitions::GetEraDefinitions().At(static_cast<uint>(ePlayerEra))->GetEmbarkedUnitStrength();
        }
    }
    int iModifier = GetCombatModifiers().GetCombatStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iCombatStrength += iModifier;
    if (iCombatStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iCorpsModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, true);
            iCombatStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iArmyModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, false);
            iCombatStrength += iArmyModifier;
        }
    }
    if (iCombatStrength > 0) iCombatStrength += GetEraStrengthModifier();
    return iCombatStrength;
}

// Linux XP2 RVA 0x2c287f0
int Instance::GetRangedCombat() const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iModifier = GetCombatModifiers().GetRangedStrengthModifier();
    int iRangedStrength = 0;
    if (pkDefinition) iRangedStrength = pkDefinition->GetRangedCombat();
    if (iModifier < 0) iModifier = 0;
    iRangedStrength += iModifier;
    if (iRangedStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iCorpsModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, true);
            iRangedStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iArmyModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, false);
            iRangedStrength += iArmyModifier;
        }
    }
    if (iRangedStrength > 0) iRangedStrength += GetEraStrengthModifier();
    return iRangedStrength;
}

// Linux XP2 RVA 0x2c288d0
int Instance::GetBombardCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iBombardStrength = 0;
    if (pkDefinition) iBombardStrength = pkDefinition->GetBombard();
    int iModifier = GetCombatModifiers().GetBombardStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iBombardStrength += iModifier;
    if (iBombardStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iBombardStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iBombardStrength += iArmyModifier;
        }
    }
    if (iBombardStrength > 0) iBombardStrength += GetEraStrengthModifier();
    return iBombardStrength;
}

// Linux XP2 RVA 0x2c28960
int Instance::GetAntiAirCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iAntiAirStrength = pkDefinition ? pkDefinition->GetAntiAirCombat() : 0;
    if (iAntiAirStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER();
            iAntiAirStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER();
            iAntiAirStrength += iArmyModifier;
        }
        int iModifier = GetCombatModifiers().GetAntiAirStrengthModifier();
        if (iModifier < 0) iModifier = 0;
        iAntiAirStrength += iModifier;
    }
    if (iAntiAirStrength > 0) iAntiAirStrength += GetEraStrengthModifier();
    return iAntiAirStrength;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c29bc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2c29c10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::HealthReligionModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2c29c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::MovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2c29cb0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::SightModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2c29d00
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::AttackRangeModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Host stream overloads imported by the XP2 DLL.
namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&);
}

namespace GameCore::AI {
namespace BehaviorTree { class BehaviorTree; }
namespace Operation { class Operation; }
class CityBuild;
class CultureAi;
class Diplomatic;
class Homeland;
class Targets;
}
namespace GameCore::Unit { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Game { class Instance; }

using PlayerProperties = FAutoVariable<Data::TypedVariantMap, GameCore::Player::Instance>;
using UnitProperties = FAutoVariable<Data::VariantMap, GameCore::Unit::IInstance>;
using Citizens = FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>;

template Data::TypedVariantMap& PlayerProperties::edit();
template void PlayerProperties::reset();
template void PlayerProperties::load(Serialization::IStream&);
template void PlayerProperties::loadDelta(Serialization::IStream&);
template void PlayerProperties::dummyLoadDelta(Serialization::IStream&);
template void PlayerProperties::save(Serialization::OStream&) const;
template void PlayerProperties::saveDelta(Serialization::OStream&) const;
template void PlayerProperties::clearDelta();
template void UnitProperties::load(Serialization::IStream&);
template void UnitProperties::save(Serialization::OStream&) const;
template void Citizens::load(Serialization::IStream&);
template void Citizens::dummyLoadDelta(Serialization::IStream&);
template void Citizens::reset();
template void FAutoVariable<GameCore::City::Gold, GameCore::City::Instance>::reset();
template void FAutoVariable<GameCore::City::Culture, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28ad800
template void FAutoVariable<GameCore::City::Growth, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28ae4e0
template void FAutoVariable<GameCore::City::Combat, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28aefd0
template void FAutoVariable<GameCore::City::Religion, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b2a90
template void FAutoVariable<GameCore::City::Resources, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b35c0
template void FAutoVariable<GameCore::City::Trade, GameCore::City::Instance>::reset();
// Linux XP2 RVA 0x28b6660
template void FAutoVariable<GameCore::City::Power, GameCore::City::Instance>::reset();
template GameCore::Random& FAutoVariable<GameCore::Random, GameCore::Game::Instance>::edit();
template const AutoVariableString& FAutoVariable<GameCore::Random, GameCore::Game::Instance>::name() const;
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::setStackTraceRemark();
template size_t FAutoVariable<GameCore::Random, GameCore::Game::Instance>::GetReleaseMemSize() const;
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::SetDeltaDesyncCallback(desyncCallbackFunction);
template uint32 FAutoVariable<GameCore::Random, GameCore::Game::Instance>::calculateDataHash(const void*, size_t) const;
template uint32 FAutoVariable<GameCore::Random, GameCore::Game::Instance>::calculateDataHash() const;

// Linux XP2 RVA 0x26925a0
template void FAutoVariable<GameCore::Random, GameCore::Game::Instance>::reset();
// Linux XP2 RVA 0x283add0
template void FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager>::reset();
// Linux XP2 RVA 0x2943440
template void FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance>::reset();
// Linux XP2 RVA 0x2ac9880
template void FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy>::reset();
// Linux XP2 RVA 0x2c3a6f0
template void FAutoVariable<GameCore::Unit::Espionage, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3b190
template void FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3bcd0
template void FAutoVariable<GameCore::Unit::GreatPerson, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3c790
template void FAutoVariable<GameCore::Unit::Religion, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3d230
template void FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3ddd0
template void FAutoVariable<GameCore::Unit::Trade, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c3e8d0
template void FAutoVariable<GameCore::Unit::Operations::OperationQueue, GameCore::Unit::Instance>::reset();
// Linux XP2 RVA 0x2c405b0
template void FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>::reset();

// Linux XP2 RVA 0x2c2d280
template void CopyAssignment(FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance>&,
                             const GameCore::Unit::RockBand&);
// Linux XP2 RVA 0x2c2d570
template void CopyAssignment(FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>&,
                             const GameCore::Unit::Hero&);

// Linux XP2 RVA 0x1ff1b70
template void FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>::reset();

// Linux XP2 RVA 0x20437e0
template void FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::reset();

// Linux XP2 RVA 0x2046a00
template void FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::reset();

// Linux XP2 RVA 0x2075450
template void FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>::reset();

// Linux XP2 RVA 0x20763d0
template void FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>::reset();

// Linux XP2 RVA 0x213f670
template void FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Homeland>::reset();

// Linux XP2 RVA 0x216d4e0
template void FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::reset();

// Linux XP2 RVA 0x21b0c40
template void FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets>::reset();

// Linux XP2 RVA 0x26c05f0
template void FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>::reset();

// Linux XP2 RVA 0x203dde0
template void CopyAssignment(FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>&,
                             const GameCore::AI::CultureAi_GreatWorks&);

// Linux XP2 RVA 0x2c29b70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::CombatModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

#ifdef _WIN32
static const int CombatModifiers_CurrentVersion = 29;
#else
static const int CombatModifiers_CurrentVersion = 28;
#endif

// Linux XP2 RVA 0x2c24370
OStream& operator<<(OStream& stream, const GameCore::Unit::CombatModifiers& value) {
    stream << CombatModifiers_CurrentVersion;
    stream << value.m_iVersusBarbarians;
    stream << value.m_iFriendlyTerritoryCombatMod;
    stream << value.m_bBypassWalls;
    stream << value.m_bEnableWallAttack;
    stream << value.m_bCannotAttack;
    stream << value.m_iFlankingBonusModifier;
    stream << value.m_iSupportBonusModifier;
    stream << value.m_iPerLuxuryAttackModifier;
    stream << value.m_bAdvancedPillaging;
    stream << value.m_iPlunderYieldModifier;
    stream << value.m_bBypassCombatUnits;
    stream << value.m_bNoReductionForDamage;
    stream << value.m_bCaptureCombatUnits;
    stream << value.m_eCapturedCombatUnitType;
    stream << value.m_iBonusAttacks;
    stream << value.m_bConductRaid;
    stream << value.m_iRaidBonus;
    stream << value.m_iStrengthReductionForDamageModifier;
    stream << value.m_iPostCombatHeal;
    stream << value.m_bCanForceRetreat;
#ifdef _WIN32
    stream << value.m_bNoBarbXPLimit;
#endif
    stream << value.m_iHigherDiploVizCombatMod;
    stream << value.m_iEachDiploVizCombatMod;
    stream << value.m_iAdjacentLevyCombatModifier;
    stream << value.m_iNumberAlliesCombatModifier;
    stream << value.m_iStrengthReductionInsufficientFuel;
    stream << value.m_iPerUnusedMovementCombatModifier;
    stream << value.m_iAdvancedCoastalRaid;
    stream << value.m_iCombatBonusAgainstDistrict;
    stream << value.m_bIgnoreRangedVsDistrictPenalty;
    stream << value.m_iWMDBlastResistance;
    stream << value.m_iWMDFalloutResistance;
    stream << value.m_iWaterDamageResistance;
    stream << value.m_iNumberHolyCitiesCombatModifier;
    stream << value.m_iNumberMilitaryPoliciesCombatModifier;
    stream << value.m_iNumberNeighborCombatBonus;
    stream << value.m_bFightWhileEmbarked;
    stream << value.m_iAntiAirStrengthModifier;
    stream << value.m_iCombatStrengthModifier;
    stream << value.m_iRangedStrengthModifier;
    stream << value.m_iBombardStrengthModifier;
    stream << value.m_iDirectLoyaltyDamage;
    return stream;
}

// Linux XP2 RVA 0x2c24590
IStream& operator>>(IStream& stream, GameCore::Unit::CombatModifiers& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_iVersusBarbarians;
    stream >> value.m_iFriendlyTerritoryCombatMod;
    stream >> value.m_bBypassWalls;
    stream >> value.m_bEnableWallAttack;
    stream >> value.m_bCannotAttack;
    ReadVersioned(stream, value.m_iFlankingBonusModifier, iVersion, 2, 0);
    ReadVersioned(stream, value.m_iSupportBonusModifier, iVersion, 2, 0);
    ReadVersioned(stream, value.m_iPerLuxuryAttackModifier, iVersion, 6, 0);
    ReadVersioned(stream, value.m_bAdvancedPillaging, iVersion, 2, false);
    ReadVersioned(stream, value.m_iPlunderYieldModifier, iVersion, 3, 0);
    ReadVersioned(stream, value.m_bBypassCombatUnits, iVersion, 4, 0);
    ReadVersioned(stream, value.m_bNoReductionForDamage, iVersion, 7, false);
    ReadVersioned(stream, value.m_bCaptureCombatUnits, iVersion, 5, false);
    ReadVersioned(stream, value.m_eCapturedCombatUnitType, iVersion, 5,
                  static_cast<GameCore::UnitTypes>(-1));
    ReadVersioned(stream, value.m_iBonusAttacks, iVersion, 8, 0);
    ReadVersioned(stream, value.m_bConductRaid, iVersion, 9, false);
    ReadVersioned(stream, value.m_iRaidBonus, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iStrengthReductionForDamageModifier, iVersion, 10, 0);
    ReadVersioned(stream, value.m_iPostCombatHeal, iVersion, 11, 0);
    ReadVersioned(stream, value.m_bCanForceRetreat, iVersion, 12, false);
#ifdef _WIN32
    ReadVersioned(stream, value.m_bNoBarbXPLimit, iVersion, 29, false);
#endif
    ReadVersioned(stream, value.m_iHigherDiploVizCombatMod, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iEachDiploVizCombatMod, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iAdjacentLevyCombatModifier, iVersion, 14, 0);
    ReadVersioned(stream, value.m_iNumberAlliesCombatModifier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_iStrengthReductionInsufficientFuel, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iPerUnusedMovementCombatModifier, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iAdvancedCoastalRaid, iVersion, 17, 0);
    ReadVersioned(stream, value.m_iCombatBonusAgainstDistrict, iVersion, 18, 0);
    ReadVersioned(stream, value.m_bIgnoreRangedVsDistrictPenalty, iVersion, 19, false);
    ReadVersioned(stream, value.m_iWMDBlastResistance, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iWMDFalloutResistance, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iWaterDamageResistance, iVersion, 23, 0);
    ReadVersioned(stream, value.m_iNumberHolyCitiesCombatModifier, iVersion, 25, 0);
    ReadVersioned(stream, value.m_iNumberMilitaryPoliciesCombatModifier, iVersion, 28, 0);
    ReadVersioned(stream, value.m_iNumberNeighborCombatBonus, iVersion, 26, 0);
    ReadVersioned(stream, value.m_bFightWhileEmbarked, iVersion, 21, false);
    ReadVersioned(stream, value.m_iAntiAirStrengthModifier, iVersion, 22, 0);
    ReadVersioned(stream, value.m_iCombatStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iRangedStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iBombardStrengthModifier, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iDirectLoyaltyDamage, iVersion, 27, 0);
    return stream;
}

// Linux XP2 RVA 0x2c24300
IStream& operator>>(IStream& stream, GameCore::Unit::HealthReligionModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraEnemyHealReligion;
    stream >> value.m_iExtraNeutralHealReligion;
    stream >> value.m_iExtraFriendlyHealReligion;
    ReadVersioned(stream, value.m_bCanHealAfterActionReligion, version, 1, false);
    return stream;
}

// Linux XP2 RVA 0x2c24c80
IStream& operator>>(IStream& stream, GameCore::Unit::MovementModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraMoves;
    stream >> value.m_iClearTerrainStartMovement;
    ReadVersioned(stream, value.m_bEnterForeignLands, version, 3, false);
    ReadVersioned(stream, value.m_bIgnoreRivers, version, 2, false);
    ReadVersioned(stream, value.m_bIgnoreCliffs, version, 2, false);
    ReadVersioned(stream, value.m_bIgnoreShores, version, 2, false);
    ReadVersioned(stream, value.m_bEscortMobility, version, 4, false);
    ReadVersioned(stream, value.m_iFriendlyTerritoryStartMovement, version, 5, 0);
    ReadVersioned(stream, value.m_iEnemyTerritoryStartMovement, version, 8, 0);
    ReadVersioned(stream, value.m_bCanParadrop, version, 6, false);
    ReadVersioned(stream, value.m_iJumpRange, version, 7, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c27370
void Instance::SetImmobile(bool bValue) {
    m_bImmobile = bValue;
}

// Linux XP2 RVA 0x2c27780
bool Instance::MovementDisabledThisTurn() const {
    if (HasAttacked()) return !GetCanMoveAfterAttacking();
    return false;
}

// Linux XP2 RVA 0x2c27ba0
Instance::TerrainTypesVector Instance::GetInvalidTerrains() const {
    TerrainTypesVector terrains;
    const int size = static_cast<int>(m_abInvalidTerrainTypes.get().size());
    for (int i = 0; i < size; ++i) {
        const GameCore::TerrainTypes eTerrain = static_cast<GameCore::TerrainTypes>(i);
        if (m_abInvalidTerrainTypes.get()[static_cast<std::size_t>(i)]) {
            terrains.push_back(eTerrain);
        }
    }
    return terrains;
}

// Linux XP2 RVA 0x2c28180
bool Instance::IsFormationMemberReadyToMove(const GameCore::Unit::Instance* compUnit) const {
    if (compUnit) {
        if (compUnit->IsDelayedDeath() || !compUnit->CanMove() || compUnit->HasPendingOperations() ||
            compUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE ||
            compUnit->GetAutomateType() != UnitAutomateTypes::NO_AUTOMATE || compUnit->IsBusy())
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c287a0
int Instance::GetEraStrengthModifier() const {
    const GameCore::EraTypes eEra = Context::Globals::GetPlayer(GetOwner()).GetEra();
    if (eEra == static_cast<GameCore::EraTypes>(-1)) return 0;
    const auto* pEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    const int iEraModifier = m_iEraStrengthModifier.get();
    return pEraInfo->GetChronologyIndex() * iEraModifier;
}

// Linux XP2 RVA 0x2c28c00
void Instance::ChangeActionCharges(int iDelta) {
    const int iOldCharges = m_iActionCharges.get();
    m_iActionCharges = Platform::Max<int>(0, iOldCharges + iDelta);
    if (iDelta != 0) {
        Reporting::Event::Send(Reporting::Event::Type(0xb2176dc4u), GetComponentID(), m_iActionCharges.get(), iOldCharges);
    }
}

// Linux XP2 RVA 0x2c28db0
bool Instance::IsEverFortifyable() const {
    if (!IsCombat() || NoDefensiveBonus()) return false;
    if (GetDomain() != GameCore::DomainTypes::DOMAIN_LAND &&
        GetDomain() != GameCore::DomainTypes::DOMAIN_IMMOBILE) return false;
    return true;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c28e00
int GameCore::Unit::Instance::GetNoDefensiveBonusCount() const {
    return 0;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c29040
void Instance::ChangeUpgradeDiscount(int iDiscount) {
    m_iUpgradeDiscount += iDiscount;
    if (m_iUpgradeDiscount.get() < 0) m_iUpgradeDiscount = 0;
}

} // namespace GameCore::Unit
