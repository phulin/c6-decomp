#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include <limits>
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/Manager.auto.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x26aeff0
bool Manager::Kill(Instance* pkUnit, bool bDelayDeletion, PlayerTypes eKillingPlayer) {
    return DestroyUnit(pkUnit, bDelayDeletion);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(Instance* pkUnit, int iMovesDelta) {
    pkUnit->ChangeMovesRemaining(FixedPoint(iMovesDelta));
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(Instance* pkUnit) {
    pkUnit->FinishMoves();
}

// Linux XP2 RVA 0x26aece0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed00
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x26aeda0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Unit_Manager.cpp"),
        91, 51, 0) Manager();
}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"

#include <algorithm>
#include <vector>

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aeeb0
Instance* Manager::InitUnit(Player::Instance* player, const char* unitType, PlotCoord location) {
    player->EditUnits();
    InitializationParameters parameters;
    parameters.m_eUnitTypeHash = Utilities::MakeHash(unitType);
    return InitUnit(player, location, parameters);
}

// Linux XP2 RVA 0x26aef20
Instance* Manager::InitUnit(Player::Instance* player, UnitTypes unitType, PlotCoord location) {
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    if (!definition) return nullptr;
    InitializationParameters parameters;
    parameters.m_eUnitTypeHash = definition->GetUnitTypeHash();
    return InitUnit(player, location, parameters);
}

// Linux XP2 RVA 0x26aefa0
Instance* Manager::InitUnit(Player::Instance* player, PlotCoord location,
                            const InitializationParameters& parameters) {
    auto* unit = player->EditUnits().Create(parameters);
    if (unit && location.IsValid()) {
        Placement::Set(unit, location, 1, 0);
    }
    return unit;
}

// Linux XP2 RVA 0x26af000
bool Manager::DestroyUnit(Instance* unit, bool delayDeletion) {
    if (!unit) return false;

    const auto layer = unit->GetLocationLayer();
    const auto& map = Map::GetInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto* adjacent = map.GetAdjacentPlot(unit->GetLocation(), static_cast<DirectionTypes>(direction));
        if (!adjacent) continue;
        const auto& occupants = map.GetUnits().GetUnits(adjacent->GetLocation(), layer);
        auto occupant = occupants.begin();
        while (occupant != occupants.end()) {
            auto* other = CManager::EditUnit(*occupant);
            if (other) {
                auto* formation = other->EditFormation();
                if (formation && formation->HasMovedIntoZOC()) {
                    formation->SetHasMovedIntoZOC(Formation::Movement::IsInZOC(formation));
                }
            }
            ++occupant;
        }
    }

    auto& pairings = ObjectPairing::Manager::GetInstance();
    const eastl::vector<Player::ComponentID, eastl::allocator> children(
        pairings.GetChildren(unit->GetComponentID()));
    for (eastl::vector<Player::ComponentID, eastl::allocator>::const_iterator itr = children.begin();
         itr != children.end(); ++itr) {
        const Player::Instance& owner = Context::Globals::GetPlayer(unit->GetOwner());
        const auto& playerUnits = owner.GetUnits();
        auto* childUnit = playerUnits.Find(itr->GetID());
        if (childUnit) Kill(childUnit, true, PlayerTypes::NO_PLAYER);
    }
    const Player::ComponentID parentID = pairings.GetParent(unit->GetComponentID());
    pairings.RemoveChild(parentID, unit->GetComponentID());
    Rules::Combat::Get().CheckForSiegeNear(unit->GetLocation(), unit->GetOwner());
    if (!unit->IsDelayedDeath() || !delayDeletion) {
        auto& units = Context::Globals::EditPlayer(unit->GetOwner()).EditUnits();
        if (delayDeletion == true) units.DelayedDestroy(unit);
        else units.Destroy(unit);
    }
    return true;
}

// Linux XP2 RVA 0x26af2c0
void Manager::ChangeDamage(Instance* unit, int delta, PlayerTypes damagedBy) {
    unit->ChangeDamage(delta);
    if (unit->IsDead()) Kill(unit, true, damagedBy);
}

// Linux XP2 RVA 0x26af300
bool Manager::DoDelayedDeath(Instance* unit) {
    if (unit->IsDelayedDeath()) {
        Kill(unit, false, PlayerTypes::NO_PLAYER);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26af340
void Manager::ChangeOwner(Instance* unit, PlayerTypes newOwner, bool levied,
                          bool moveToValidLocation, Instance** outputUnit) {
    if (!unit) return;
    Player::ComponentID originalUnitId = unit->GetComponentID();
    (void)originalUnitId;
    UnitTypes type = unit->GetType();
    PlayerTypes originalOwner = unit->GetOriginalOwner();
    bool isEmbarked = unit->IsEmbarked();
    (void)isEmbarked;
    int buildCharges = unit->GetBuildCharges();
    int damage = unit->GetDamage();
    PlotCoord location = unit->GetLocation();
    MilitaryFormationTypes militaryFormation = unit->GetMilitaryFormation();
    const int experiencePoints = unit->GetExperience().GetExperiencePoints();
    const int level = unit->GetExperience().GetLevel();
    const bool canPromote = unit->GetExperience().CanPromote();

    const int promotionCount = Definitions::GetUnitPromotionDefinitions().GetCount();
    std::vector<UnitPromotionTypes> promotions;
    for (int i = 0; i < promotionCount; ++i) {
        if (unit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(i)))
            promotions.push_back(static_cast<UnitPromotionTypes>(i));
    }

    Kill(unit, true, PlayerTypes::NO_PLAYER);
    auto& player = Context::Globals::GetPlayer(newOwner);
    InitializationParameters parameters;
    parameters.m_StartsLevied = levied;
    parameters.m_eUnitTypeHash = Types::GetHash(type);
    auto* replacement = InitUnit(&player, PlotCoord(), parameters);
    if (replacement) {
        replacement->SetOriginalOwner(originalOwner);
        const uint validateOptions = moveToValidLocation ? 0x10 : 0;
        if (Placement::Set(replacement, location, 1, validateOptions)) {
            replacement->SetLevied(levied);
            if (buildCharges > 0) replacement->ChangeBuildCharges(buildCharges - replacement->GetBuildCharges());
            replacement->SetDamage(damage);
            replacement->SetMilitaryFormation(militaryFormation);
            for (const auto promotion : promotions) replacement->EditExperience().SetPromotion(promotion);
            replacement->EditExperience().SetLevelAndExperience(level, experiencePoints);
            replacement->EditExperience().ResetCanPromote(canPromote);
            replacement->FinishMoves();
            replacement->SetProcessedTurn(true);
            Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(replacement, nullptr);
        } else {
            Kill(replacement, true, PlayerTypes::NO_PLAYER);
        }
    }
    if (outputUnit) *outputUnit = replacement;
}

// Linux XP2 RVA 0x26af6a0
void Manager::Heal(Instance* unit) {
    Rules::Units::Get().HealUnit(unit);
}

// Linux XP2 RVA 0x26af6c0
void Manager::RestoreMovement(Instance* unit) {
    if (!unit) return;
    FixedPoint xMaxMoves(unit->GetMaxMoves());
    FixedPoint xMovesRemaining(unit->GetMovesRemaining());
    if (xMaxMoves != xMovesRemaining) {
        unit->ChangeMovesRemaining(xMaxMoves - unit->GetMovesRemaining());
        Reporting::Event::Send(0x6e8a2f93, unit->GetComponentID(), xMaxMoves);
    }
    bool bCanHeal = !unit->IsBarbarian();
    if (unit->GetActivityType() == static_cast<UnitActivityTypes>(0x5ff1bbdf)) {
        bCanHeal &= unit->GetHealthModifiers().CanHealAfterAction();
    }
    unit->SetEligibleToHeal(bCanHeal);
}

// Linux XP2 RVA 0x26af7d0
void Manager::RestoreMovement(Formation::Instance* formation) {
    if (!formation) return;
    auto& units = Context::Globals::EditPlayer(formation->GetOwner()).EditUnits();
    const auto count = formation->GetUnitCount();
    for (unsigned int i = 0; i < count; ++i) {
        if (auto* unit = units.Find(formation->GetUnitID(i))) RestoreMovement(unit);
    }
    formation->RestoreMovement();
}

// Linux XP2 RVA 0x26af860
void Manager::RestoreAttacksRemaining(Instance* unit) {
    unit->SetAttacksRemaining(unit->GetMaxNumAttacks());
}

// Linux XP2 RVA 0x26af8c0
bool Manager::AreTheSameType(UnitTypes firstType, UnitTypes secondType) const {
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto* first = definitions.At(static_cast<uint>(firstType));
    const auto* second = definitions.At(static_cast<uint>(secondType));
    if (!first || !second) return false;
    DomainTypes firstDomain = static_cast<DomainTypes>(first->GetDomainHash());
    DomainTypes secondDomain = static_cast<DomainTypes>(second->GetDomainHash());
    if (!(firstDomain == DomainTypes::HASH_DOMAIN_HOVER && secondDomain == DomainTypes::HASH_DOMAIN_HOVER)) {
        if (firstDomain == DomainTypes::HASH_DOMAIN_HOVER)
            firstDomain = secondDomain;
        else if (secondDomain == DomainTypes::HASH_DOMAIN_HOVER)
            secondDomain = firstDomain;
    }
    if (firstDomain != secondDomain || firstDomain == DomainTypes::HASH_DOMAIN_AIR) return false;
    if (first->IsMakeTradeRoute() || second->IsMakeTradeRoute()) return false;
    if (AreSameFormationClass(first, second)) return true;
    bool bUnit1Combat = (first->GetCombat() <= 0) ? first->GetRange() > 0 : true;
    bool bUnit2Combat = (second->GetCombat() <= 0) ? second->GetRange() > 0 : true;
    if (bUnit2Combat == bUnit1Combat && AreSameFormationClass(first, second)) return true;
    return false;
}

// Linux XP2 RVA 0x26af9f0
bool Manager::AreSameFormationClass(UnitTypes firstType, UnitTypes secondType) const {
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto* first = definitions.At(static_cast<uint>(firstType));
    const auto* second = definitions.At(static_cast<uint>(secondType));
    return AreSameFormationClass(first, second);
}

// Linux XP2 RVA 0x26afa40
bool Manager::AreSameFormationClass(Definition::UnitReference first,
                                    Definition::UnitReference second) const {
    return first && second && first->GetFormationClassHash() == second->GetFormationClassHash();
}

// Linux XP2 RVA 0x26afb70
void Manager::SetHiddenVisibility(Instance* unit, bool hidden) {
    if (!unit) return;
    PlotCoord kUnitLocation = unit->GetLocation();
    if (kUnitLocation.IsValid()) {
        const auto& kLocalPlayerVisibility = Context::Globals::GetLocalPlayerVisibility();
        bool bPrevLocalVisibility = kLocalPlayerVisibility.IsVisible(kUnitLocation) &&
                                    kLocalPlayerVisibility.IsVisible(unit);
        unit->SetHiddenVisibility(hidden);

        bool bNewLocalVisibility = false;
        RevealedState eNewLocalRevealedState = RevealedState::NOT_REVEALED;
        const auto& kPlayerVisibility = Context::Globals::GetPlayerVisibility(unit->GetOwner());
        PlayerTypes eLocalPlayer = Context::Globals::GetLocalPlayer();
        if (eLocalPlayer == unit->GetOwner() || kPlayerVisibility.HasOutgoingVisibilityTo(eLocalPlayer)) {
            bNewLocalVisibility = true;
            eNewLocalRevealedState = RevealedState::REVEALED_VISIBLE;
        } else if (kLocalPlayerVisibility.IsVisible(kUnitLocation) && kLocalPlayerVisibility.IsVisible(unit)) {
            bNewLocalVisibility = true;
            eNewLocalRevealedState = kLocalPlayerVisibility.GetRevealedState(kUnitLocation);
        }
        if (bNewLocalVisibility != bPrevLocalVisibility) {
            if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                Reporting::Event::Send(0xc1300ee7,
                    Reporting::Value(0xf0548bb7, unit->GetComponentID()),
                    Reporting::Value(0xd6fcf3e4, static_cast<int>(eNewLocalRevealedState)),
                    Reporting::Value(0x6e05ff7, false));
            }
        }
    } else {
        unit->SetHiddenVisibility(hidden);
    }
}

// Linux XP2 RVA 0x26aff80
bool Manager::GetMoveToPath(const Player::ComponentID& unitID, uint endPlotID,
                            MovementNodeArray& movementNodes, MovementObstacles& obstacles) {
    obstacles.rivers.clear();
    const Map::Instance& kMap = *Context::Globals::GetMap();
    if (static_cast<uint>(kMap.GetPlotCount()) <= endPlotID) return false;
    movementNodes.clear();

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(unitID.GetOwner());
    Instance* pkUnit = kPlayer.GetUnits().Find(unitID.GetID());
    const Map::Plot::Instance* pkPlot = kMap.GetPlot(static_cast<int>(endPlotID));
    const auto& kPlayerVis = kMap.GetPlayerVisibility(unitID.GetOwner());
    bool bResult = false;
    if (pkUnit && pkPlot) {
        uint uiModifiers = 0x4000;
        if (pkUnit->CanAttack() && pkUnit->GetAttacksRemaining() > 0) uiModifiers |= 0x10;
        Pathfinder::ResultNodeArray pathList;
        int iTurns = Formation::Movement::TestMoveTo(pathList, pkUnit->GetFormation(), pkPlot->GetLocation(), uiModifiers);
        if (iTurns > 0) {
            bResult = true;
            if (pathList.size() > 0) {
                const auto& kRouteManager = Map::Route::Manager::Get();
                int iMapWidth = kMap.GetGridWidth();
                int iMapHeight = kMap.GetGridHeight();
                bool bMapWrapX = kMap.IsWrapX();
                bool bMapWrapY = kMap.IsWrapY();
                movementNodes.resize(pathList.size());
                uint uiIndex = pathList.size();
                int iNextNodePortalDestination = -1;
                while (uiIndex != 0) {
                    --uiIndex;
                    const Pathfinder::ResultNode& kSourceNode = pathList[uiIndex];
                    MovementNode& kDestNode = movementNodes[uiIndex];
                    kDestNode.Copy(kSourceNode);
                    kDestNode.m_iPortalDestination = static_cast<short>(iNextNodePortalDestination);
                    iNextNodePortalDestination = -1;
                    pkPlot = kMap.GetPlot(kSourceNode.m_iX, kSourceNode.m_iY);
                    bool bIsRevealed = kPlayerVis.IsRevealed(pkPlot->GetIndex());

                    if (pkPlot->IsRiver() && uiIndex > 0) {
                        const Pathfinder::ResultNode& kNextSourceNode = pathList[uiIndex - 1];
                        DirectionTypes direction = kMap.GetDirectionToPlot(
                            kSourceNode.m_iX, kSourceNode.m_iY,
                            kNextSourceNode.m_iX, kNextSourceNode.m_iY);
                        if (pkPlot->IsRiverCrossing(direction)) {
                            if (kPlayerVis.IsRevealed(pkPlot->GetIndex()) ||
                                (kMap.IsPlot(kNextSourceNode.m_iX, kNextSourceNode.m_iY) &&
                                 kPlayerVis.IsRevealed(kMap.GetPlotIndex(kNextSourceNode.m_iX, kNextSourceNode.m_iY)))) {
                                obstacles.rivers.push_back(Movement::PlotEntry(
                                    kMap.GetPlotIndex(kSourceNode.m_iX, kSourceNode.m_iY)));
                            }
                        }
                    }

                    if (bIsRevealed && uiIndex > 0) {
                        const Pathfinder::ResultNode& kNextSourceNode = pathList[uiIndex - 1];
                        if (kSourceNode.GetLocation() != kNextSourceNode.GetLocation()) {
                            if (!Map::IsAdjacentPlotCoord(kSourceNode.GetLocation(), kNextSourceNode.GetLocation(),
                                                          iMapWidth, iMapHeight, bMapWrapX, bMapWrapY)) {
                                const auto* pkFromPlotPortal = kRouteManager.GetPortalAtPlot(kSourceNode.GetLocation());
                                const auto* pkToPlotPortal = kRouteManager.GetPortalAtPlot(kNextSourceNode.GetLocation());
                                if (pkFromPlotPortal && pkToPlotPortal) {
                                    const auto* pkArea = kRouteManager.GetSharedArea(
                                        kSourceNode.GetLocation(), kNextSourceNode.GetLocation());
                                    if (pkArea) {
                                        kDestNode.m_iPortalSource = static_cast<short>(
                                            kRouteManager.GetSourcePlotInArea(pkArea, pkFromPlotPortal->GetSourcePlots()));
                                        iNextNodePortalDestination = kRouteManager.GetSourcePlotInArea(
                                            pkArea, pkToPlotPortal->GetSourcePlots());
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x26b04a0
bool Manager::TryReBase(Instance* unit, const Map::Plot::Instance* currentBasePlot, bool forced) {
    if (!unit || unit->IsDelayedDeath()) return false;
    eastl::vector<unsigned int, eastl::allocator> locations;
    locations.reserve(0x40);
    Rules::Movement::Get().GetReBaseLocations(unit, currentBasePlot, locations);
    if (locations.size() == 0) return false;
    const auto* destination = Map::GetInstance().GetPlot(static_cast<int>(locations.front()));
    return !destination ? false : ReBaseUnit(unit, currentBasePlot->GetLocation(), destination->GetLocation(), forced);
}

// Linux XP2 RVA 0x26b05c0
bool Manager::ReBaseUnit(Instance* unit, const PlotCoord& currentLocation,
                         const PlotCoord& targetLocation, bool forced) {
    if (!targetLocation.IsValid()) return false;

    bool bIsRebased = false;
    auto& kPairingMgr = ObjectPairing::Manager::GetInstance();
    auto* pkDistrict = City::CManager::EditDistrictAt(targetLocation);
    if (pkDistrict && pkDistrict->GetOwner() == unit->GetOwner() && pkDistrict->IsComplete() &&
        !pkDistrict->IsPillaged() && pkDistrict->GetAirSlots() > 0) {
        if (kPairingMgr.GetParent(unit->GetComponentID()) == pkDistrict->GetComponentID()) {
            bIsRebased = true;
        } else if (pkDistrict->GetAirSlots() > kPairingMgr.GetNumChildren(pkDistrict->GetComponentID())) {
            kPairingMgr.MoveChild(pkDistrict->GetComponentID(), unit->GetComponentID());
            bIsRebased = true;
        }
    }

    if (!bIsRebased) {
        const Map::ComponentIDFixedVector& kPlotUnits = Map::GetInstance().GetUnits().GetUnits(targetLocation);
        for (Player::ComponentID kPlotUnit : kPlotUnits) {
            const Unit::Instance* pkPlotUnit = CManager::GetUnit(kPlotUnit);
            if (pkPlotUnit && pkPlotUnit->GetOwner() == unit->GetOwner()) {
                if (kPairingMgr.GetParent(unit->GetComponentID()) == kPlotUnit) {
                    bIsRebased = true;
                    break;
                }
                if (pkPlotUnit->GetAirSlots() > 0 &&
                    pkPlotUnit->GetAirSlots() > kPairingMgr.GetNumChildren(kPlotUnit)) {
                    kPairingMgr.MoveChild(kPlotUnit, unit->GetComponentID());
                    bIsRebased = true;
                    break;
                }
            }
        }
    }

    if (!bIsRebased) {
        const Map::Plot::Instance* plot = Map::GetInstance().GetPlot(targetLocation);
        if (plot && plot->GetImprovementType() != static_cast<ImprovementTypes>(-1) &&
            plot->GetImprovementOwner() == unit->GetOwner()) {
            const Definition::ImprovementReference& improvementDef =
                Definitions::GetImprovementDefinitions().At(static_cast<uint>(plot->GetImprovementType()));
            const int airSlotCount = improvementDef->GetAirSlots();
            if (airSlotCount > 0) {
                Player::ComponentID kImprovementID = plot->GetImprovementID();
                if (kPairingMgr.GetParent(unit->GetComponentID()) == kImprovementID) {
                    bIsRebased = true;
                } else if (airSlotCount > kPairingMgr.GetNumChildren(plot->GetImprovementID())) {
                    kPairingMgr.MoveChild(kImprovementID, unit->GetComponentID());
                    bIsRebased = true;
                }
            }
        }
    }
    if (!bIsRebased) return false;

    Operations::Manager::Edit().SetActivityType(unit, static_cast<UnitActivityTypes>(0xb29e7722));
    unit->ChangeMovesRemaining(FixedPoint(unit->GetMaxMoves()));
    unit->EditFormation()->RestoreMovement();
    Formation::Movement::MoveTo(unit->EditFormation(), targetLocation, 0x800);
    unit->FinishMoves();
    if (forced) {
        auto message = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_FORCED_REBASE_MESSAGE");
        auto summary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_FORCED_REBASE_SUMMARY");
        summary << unit->GetName();
        Reporting::Notification::Send(unit->GetOwner(), 0xf9daff70,
                                      currentLocation, message, summary);
    }
    return true;
}

// Linux XP2 RVA 0x26b0aa0
bool Manager::MoveUnit(Instance* unit, const PlotCoord& location) {
    if (!location.IsValid()) return false;
    const auto& map = Map::GetInstance();
    if (!map.GetPlot(location)) return false;
    Formation::Movement::MoveTo(unit->EditFormation(), location, 0x800);
    unit->FinishMoves();
    return true;
}

// Linux XP2 RVA 0x26b0b20
bool Manager::PlaceUnit(Instance* unit, const PlotCoord& location) {
    if (!location.IsValid()) return false;
    const auto& map = Map::GetInstance();
    if (!map.GetPlot(location)) return false;
    const bool placed = Placement::Set(unit->EditFormation(), location, 1, 0x50);
    unit->FinishMoves();
    return placed;
}

// Linux XP2 RVA 0x26afd90
FAutoArchive* Manager::CreateUnit(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* unit = Context::Globals::EditPlayer(id.GetPlayer()).EditUnits().CreateAt(id.GetID());
    if (unit) {
        unit->GetAutoArchive().load(archiveData);
        unit->PostAutoArchiveCreate();
        unit->RestoreVisualState();
        return &unit->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto* unit = Edit().EditUnit(id);
    if (!unit) return false;
    Edit().Kill(unit, false, PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x26afe80
FAutoArchive* Manager::CreateFormation(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* formation = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations().CreateAt(id.GetID());
    if (formation) {
        formation->GetAutoArchive().load(archiveData);
        formation->PostAutoArchiveCreate();
        return &formation->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& formations = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations();
    auto* formation = formations.Find(id.GetID());
    if (formation) {
        formations.Destroy(formation);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26afa70
const EraTypes Manager::GetEra(Definition::UnitReference pUnitInfo) const {
    auto result = EraTypes::NO_ERA;
    if (!pUnitInfo) return result;
    if (Context::Globals::GetContext()) {
        const auto& eras = Definitions::GetEraDefinitions();
        const auto start = Context::Globals::GetContext()->GetConfiguration().GetStartEra();
        // XP2 uses chronology for the fallback and collection indices for prerequisites.
        result = static_cast<EraTypes>(eras.Find(static_cast<uint>(start))->GetChronologyIndex());
    }
    int chronology = std::numeric_limits<int>::min();
    if (const auto* tech = pUnitInfo->GetPrereqTechReference()) {
        const auto* era = tech->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    if (const auto* civic = pUnitInfo->GetPrereqCivicReference()) {
        const auto* era = civic->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    return result;
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c016f8
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x26aec30
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
    for (uint i = size(); i-- > 0;) {
        const MovementNode& kNode = at(i);
        if (i == 0) {
            if (kNode.m_iData2 == iTurn)
                return &kNode;
            return nullptr;
        } else {
            if (kNode.m_iData2 == iTurn && at(i - 1).m_iData2 > iTurn)
                return &kNode;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x26aec20
void MovementNode::Copy(const Pathfinder::ResultNode& kSrc) {
    Pathfinder::ResultNode::operator=(kSrc);
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x26aee70
void GameCore::Unit::Manager::Uninitialize() {
}
