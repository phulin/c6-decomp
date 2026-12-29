#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaKudos/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaWarning/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Allied/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AnarchyBegins/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityStateInfluence/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWMade/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DeclaredFriendship/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Delegation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Denounced/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Embassy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GovernmentChanged/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/PolicyEnacted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchAgreement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeDeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeRenege/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDBuilt/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/BeachResortCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CulturevateCivic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/EraChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NationalParkCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NaturalWonderFound/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RandomEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RelicReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchedTech/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/InquisitionLaunched/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NewReligiousMajority/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PantheonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ReligionFounded/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/RockConcert/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyBreachDam/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyCaptured/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyDisruptRocketry/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyFomentUnrest/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyGreatWorkHeist/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyNeutralizeGovernor/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyRecruitPartisans/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySabotageProduction/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySiphonFunds/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyStealTechBoost/Functions.hpp"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x29b5d30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AgendaData& value) {
    stream << CurrentVersion;
    stream << static_cast<int>(value.eAgendaLeader);
    stream << static_cast<int>(value.eOtherLeader);
    stream << static_cast<int>(value.eOtherPlayer);
    stream << value.uiModifierHash;
    return stream;
}

// Linux XP2 RVA 0x29b5da0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AgendaData& value) {
    int version;
    stream >> version;
    int leader;
    stream >> leader;
    value.eAgendaLeader = static_cast<GameCore::LeaderTypes>(leader);
    stream >> leader;
    value.eOtherLeader = static_cast<GameCore::LeaderTypes>(leader);
    ReadVersioned(stream, value.eOtherPlayer, version, 5, GameCore::PlayerTypes::NO_PLAYER);
    stream >> value.uiModifierHash;
    return stream;
}

// Linux XP2 RVA 0x29b5e30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::AnarchyData& value) {
    stream << CurrentVersion;
    stream << value.eOldGov;
    stream << value.eNewGov;
    stream << value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5e80
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::AnarchyData& value) {
    int version;
    stream >> version;
    stream >> value.eNewGov;
    stream >> value.eOldGov;
    stream >> value.iTurns;
    return stream;
}

// Linux XP2 RVA 0x29b5ed0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ArtifactData& value) {
    stream << CurrentVersion;
    stream << value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f00
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ArtifactData& value) {
    int version;
    stream >> version;
    stream >> value.eGreatWork;
    return stream;
}

// Linux XP2 RVA 0x29b5f30
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f60
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    return stream;
}

// Linux XP2 RVA 0x29b5f90
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityBuildingData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    stream << value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b5fd0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eBuilding;
    return stream;
}

// Linux XP2 RVA 0x29b6010
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityDistrictData& value) {
    stream << CurrentVersion;
    stream << value.cityID;
    stream << value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6050
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityDistrictData& value) {
    int version;
    stream >> version;
    stream >> value.cityID;
    stream >> value.eDistrict;
    return stream;
}

// Linux XP2 RVA 0x29b6090
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::CityStateData& value) {
    stream << CurrentVersion;
    stream << value.eCityState;
    stream << value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b60d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::CityStateData& value) {
    int version;
    stream >> version;
    stream >> value.eCityState;
    stream >> value.iInfluenceAdded;
    return stream;
}

// Linux XP2 RVA 0x29b6110
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ConquerCityData& value) {
    stream << CurrentVersion;
    stream << value.eOldOwner;
    stream << value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6150
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ConquerCityData& value) {
    int version;
    stream >> version;
    stream >> value.eOldOwner;
    stream >> value.newCityID;
    return stream;
}

// Linux XP2 RVA 0x29b6190
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GovernmentData& value) {
    stream << CurrentVersion;
    stream << value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GovernmentData& value) {
    int version;
    stream >> version;
    stream >> value.eGovernment;
    return stream;
}

// Linux XP2 RVA 0x29b61f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::GreatPersonData& value) {
    stream << CurrentVersion;
    stream << value.eUnitType;
    stream << value.eGreatPersonClassType;
    stream << value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6240
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::GreatPersonData& value) {
    int version;
    stream >> version;
    stream >> value.eUnitType;
    stream >> value.eGreatPersonClassType;
    stream >> value.eGreatPersonIndividualType;
    return stream;
}

// Linux XP2 RVA 0x29b6290
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OtherPlayerData& value) {
    stream << CurrentVersion;
    stream << value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OtherPlayerData& value) {
    int version;
    stream >> version;
    stream >> value.eOtherPlayer;
    return stream;
}

// Linux XP2 RVA 0x29b62f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerBeliefData& value) {
    stream << CurrentVersion;
    stream << value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6320
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerBeliefData& value) {
    int version;
    stream >> version;
    stream >> value.eBelief;
    return stream;
}

// Linux XP2 RVA 0x29b6350
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerCivicData& value) {
    stream << CurrentVersion;
    stream << value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b6380
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerCivicData& value) {
    int version;
    stream >> version;
    stream >> value.eCivic;
    return stream;
}

// Linux XP2 RVA 0x29b63b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerEraData& value) {
    stream << CurrentVersion;
    stream << value.eOldEra;
    stream << value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b63f0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerEraData& value) {
    int version;
    stream >> version;
    stream >> value.eOldEra;
    stream >> value.eNewEra;
    return stream;
}

// Linux XP2 RVA 0x29b6430
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerFeatureData& value) {
    stream << CurrentVersion;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6460
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerFeatureData& value) {
    int version;
    stream >> version;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x29b6490
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerReligionData& value) {
    stream << CurrentVersion;
    stream << value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerReligionData& value) {
    int version;
    stream >> version;
    stream >> value.eReligion;
    return stream;
}

// Linux XP2 RVA 0x29b64f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlayerTechData& value) {
    stream << CurrentVersion;
    stream << value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6520
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlayerTechData& value) {
    int version;
    stream >> version;
    stream >> value.eTech;
    return stream;
}

// Linux XP2 RVA 0x29b6550
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PlotData& value) {
    stream << CurrentVersion;
    stream << value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b6580
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PlotData& value) {
    int version;
    stream >> version;
    stream >> value.kCoord;
    return stream;
}

// Linux XP2 RVA 0x29b65b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::PolicyData& value) {
    stream << CurrentVersion;
    stream << value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b65e0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::PolicyData& value) {
    int version;
    stream >> version;
    stream >> value.ePolicy;
    return stream;
}

// Linux XP2 RVA 0x29b6690
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RandomEventData& value) {
    stream << CurrentVersion;
    stream << value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b66c0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RandomEventData& value) {
    int version;
    stream >> version;
    stream >> value.eEvent;
    return stream;
}

// Linux XP2 RVA 0x29b67b0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::SpyData& value) {
    stream << CurrentVersion;
    stream << value.eSpyPlayer;
    stream << value.cityID;
    stream << value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b6800
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::SpyData& value) {
    int version;
    stream >> version;
    stream >> value.eSpyPlayer;
    stream >> value.cityID;
    stream >> value.bDetected;
    return stream;
}

// Linux XP2 RVA 0x29b68e0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDData& value) {
    stream << CurrentVersion;
    stream << value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6910
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDData& value) {
    int version;
    stream >> version;
    stream >> value.count;
    return stream;
}

// Linux XP2 RVA 0x29b6940
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::WMDStrikeData& value) {
    stream << CurrentVersion;
    stream << value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b6970
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::WMDStrikeData& value) {
    int version;
    stream >> version;
    stream >> value.eWMD;
    return stream;
}

// Linux XP2 RVA 0x29b69a0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b69d0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    return stream;
}

// Linux XP2 RVA 0x29b6a00
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    stream << value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6a40
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.eImprovement;
    return stream;
}

// Linux XP2 RVA 0x29b6be0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitPromotionData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    stream << value.ePromotion;
    return stream;
}

// Linux XP2 RVA 0x29b6c20
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitPromotionData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    stream >> value.ePromotion;
    return stream;
}

// Linux XP2 RVA 0x29b6610
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ProjectData& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eProject), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6650
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ProjectData& value) {
    int version;
    stream >> version;
    value.eProject = static_cast<GameCore::ProjectTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x29b66f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RockConcertData& value) {
    stream << CurrentVersion;
    stream << value.eBandPlayer;
    stream << value.cityID;
    stream << value.szBandName;
    stream << value.eResult;
    return stream;
}

// Linux XP2 RVA 0x29b6750
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RockConcertData& value) {
    int version;
    stream >> version;
    stream >> value.eBandPlayer;
    stream >> value.cityID;
    stream >> value.szBandName;
    stream >> value.eResult;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x29b6850
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::StrategyData& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.iStrategy), GameCore::Definitions::GetStrategyDefinitions());
    stream << value.bStarted;
    return stream;
}

// Linux XP2 RVA 0x29b68a0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::StrategyData& value) {
    int version;
    stream >> version;
    value.iStrategy = static_cast<int>(ReadHashToIndex(stream, GameCore::Definitions::GetStrategyDefinitions()));
    stream >> value.bStarted;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x29b6a80
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eImprovement), GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eBuilding), GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6af0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    value.eImprovement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 6, -1));
    value.eBuilding = static_cast<GameCore::BuildingTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetBuildingDefinitions(), version, 6, -1));
    value.eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetDistrictDefinitions(), version, 6, -1));
    if (version < 6) {
        stream >> value.eImprovement;
        stream >> value.eBuilding;
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

namespace Serialization {

// Linux XP2 RVA 0x29b6c60
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OccurrenceList& items) {
    stream << static_cast<unsigned>(items.size());
    for (auto it = items.begin(); it != items.end(); ++it) {
        const auto* item = (*it).get();
        stream << static_cast<unsigned>(item->GetType());
        item->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x29b6d30
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OccurrenceList& items) {
    unsigned count;
    stream >> count;
    auto& manager = GameCore::Game::Gossip::Manager::Edit();
    for (; count; --count) {
        unsigned type;
        stream >> type;
        auto* item = manager.CreateOccurrence(static_cast<GameCore::GossipTypes>(type));
        item->Read(stream);
        // XP2 constructs the shared_ptr from Occurrence*, whose vtable has no
        // destructor. Deleting a derived occurrence through this base is unsafe.
        const std::shared_ptr<GameCore::Game::Gossip::Occurrence> occurrence(item);
        items.push_back(occurrence);
    }
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_ptr64.inl"
#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Game/Gossip/Descriptions.inl"
#endif
#include "Reconstruction/inc/GameCore/Game/Gossip/OccurrenceFactories.inl"

namespace Serialization {
IStream& operator>>(IStream&, GameCore::GossipTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::GossipTypes&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
} // namespace Serialization

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b6df0
void Occurrence::Read(Serialization::IStream& loadFrom) {
    Serialization::operator>>(loadFrom, m_eType);
    loadFrom >> m_iGameTurn;
    Serialization::operator>>(loadFrom, m_eViewedPlayer);
}

// Linux XP2 RVA 0x29b6e30
void Occurrence::Write(Serialization::OStream& saveTo) const {
    Serialization::operator<<(saveTo, m_eType);
    saveTo << m_iGameTurn;
    Serialization::operator<<(saveTo, m_eViewedPlayer);
}

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace AgendaKudos {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b6e70
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7050
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnKudoSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b70e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnKudoSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7180
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaKudos

namespace AgendaWarning {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b71b0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7390
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarningSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7420
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarningSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b74c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaWarning

namespace Allied {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ALLIED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b74f0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7650
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAllianceDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b76e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAllianceDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7780
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Allied

namespace AnarchyBegins {

using Item = OccurrenceInstance<AnarchyData, GossipTypes::GOSSIP_ANARCHY_BEGINS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b77b0
void Handler(const Player::Instance* player, GovernmentTypes newGov, GovernmentTypes, int) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eNewGov = newGov;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b78f0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAnarchyBegins.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7980
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAnarchyBegins.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7a20
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AnarchyBegins

namespace CityStateInfluence {

using Item = OccurrenceInstance<CityStateData, GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b97a0
void Handler(Player::Instance* player1, Player::Instance* player2, int, PlayerTypes, bool) {
    if (!player1->IsMajor()) return;
    const auto& tokens = player2->GetInfluence();
    if (tokens.GetTokensReceived(player1->GetID()) < tokens.GetMostTokensReceived()) return;
    auto* gossip = Item::Create(player1->GetID());
    gossip->data.eCityState = player2->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b99c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9a60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityStateInfluence

namespace DeclaredFriendship {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba170
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba2d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFriendshipDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba360
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFriendshipDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba400
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DeclaredFriendship

namespace Delegation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba430
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba5a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDelegationEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba630
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDelegationEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba6d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Delegation

namespace Denounced {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba700
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerDenounced.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba8f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerDenounced.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Denounced

namespace DOWMade {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bad90
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29baef0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29baf80
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb020
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWMade

namespace DOWReceived {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb050
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb1c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb250
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb2f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWReceived

namespace Embassy {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb320
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb490
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnEmbassyEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb520
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnEmbassyEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb5c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Embassy

namespace GovernmentChanged {

using Item = OccurrenceInstance<GovernmentData, GossipTypes::GOSSIP_CHANGE_GOVERNMENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bbb60
void Handler(const Player::Instance* player, GovernmentTypes government) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eGovernment = government;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbca0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGovernmentEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bbd30
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGovernmentEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbdd0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GovernmentChanged

namespace PolicyEnacted {

using Item = OccurrenceInstance<PolicyData, GossipTypes::GOSSIP_POLICY_ENACTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd920
void Handler(Player::Instance* player, PolicyTypes policy) {
    const uint type = Utilities::MakeHash("GOSSIP_POLICY_ENACTED");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        const auto age = Rules::Era::Get().GetEraOfPrereqs(policy);
        if (static_cast<int>(age) <= static_cast<int>(player->GetEra()) - limit) return;
    }
    Definitions::GetPolicyDefinitions();
    auto* gossip = Item::Create(player->GetID());
    gossip->data.ePolicy = policy;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdb10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPolicyEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bdba0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPolicyEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdc40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PolicyEnacted

namespace ResearchAgreement {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be7c0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be920
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnResearchAgreementDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be9b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnResearchAgreementDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bea50
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchAgreement

namespace TradeDeal {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1ac0
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1cc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1d50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1df0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeDeal

namespace TradeRenege {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1e20
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Item::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1fe0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealItemReneged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2070
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealItemReneged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2110
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeRenege

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace ArtifactExtracted {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7a50
void Handler(Unit::Instance* unit, Map::Plot::Instance*, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7bb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnArtifactExtracted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7c40
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnArtifactExtracted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7ce0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ArtifactExtracted

namespace CampDestroyed {

using Item = OccurrenceInstance<UnitImprovementData, GossipTypes::GOSSIP_CLEAR_CAMP>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b89a0
void Handler(ImprovementTypes improvement, const Unit::Instance* unit) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    if (!Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))->IsBarbarianCamp()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8b40
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementDestroyedByUnit.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8bd0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementDestroyedByUnit.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8c70
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CampDestroyed

namespace GreatPersonCreated {

using Item = OccurrenceInstance<GreatPersonData, GossipTypes::GOSSIP_GREATPERSON_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb8a0
void Handler(Unit::Instance* unit, GreatPersonIndividualTypes greatPerson, YieldTypes, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnitType = unit->GetType();
    gossip->data.eGreatPersonIndividualType = greatPerson;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bba00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGreatPersonCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bba90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGreatPersonCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbb30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GreatPersonCreated

namespace LandUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_LAND_UNIT_LEVEL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bbe00
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_LAND) return;
    const uint type = Utilities::MakeHash("GOSSIP_LAND_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbfb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc0e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LandUnitPromoted

namespace NavalUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bcc60
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_SEA) return;
    const uint type = Utilities::MakeHash("GOSSIP_NAVAL_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bce10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcea0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcf40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NavalUnitPromoted

namespace Pillage {

using Item = OccurrenceInstance<UnitImprovementBuildingData, GossipTypes::GOSSIP_PILLAGE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd570
void Handler(const Unit::Instance* unit, ImprovementTypes improvement, BuildingTypes building, DistrictTypes district, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    gossip->data.eBuilding = building;
    gossip->data.eDistrict = district;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd7c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPillage.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd850
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPillage.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd8f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Pillage

namespace SettlerCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_SETTLER>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2140
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    if (!Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()))->IsFoundCity()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c22c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2350
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c23f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SettlerCreated

namespace UnitCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_UNIT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2420
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    const uint type = Utilities::MakeHash("GOSSIP_TRAIN_UNIT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(unit->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(unit->GetOwner()).GetEra()) - definition->GetErasUntilObsolete()) return;
    // Only the world's first unit of its kind is news.
    if (Stats::Get().GetNumUnitsConstructed(unit->GetType()) != 1) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2680
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2710
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c27b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace UnitCreated

namespace WMDBuilt {

using Item = OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2b70
void Handler(Player::Instance* builder, int count) {
    if (!builder->IsMajor()) return;
    auto* gossip = Item::Create(builder->GetID());
    gossip->data.count = count;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2ce0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWMDBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2d70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWMDBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2e10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDBuilt

namespace WMDCityStrike {

using Item = OccurrenceInstance<WMDStrikeData, GossipTypes::GOSSIP_WMD_CITY_STRIKE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2e40
void Handler(City::Instance* city, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eWMD = static_cast<int>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2fb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c30e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDCityStrike

namespace WMDStrike {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_WMD_STRIKE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c3110
void Handler(Unit::Instance* unit, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = static_cast<UnitTypes>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3280
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3310
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c33b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDStrike

} // namespace GameCore::Game::Gossip

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace BarbarianInvasionStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7d10
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7e90
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianInvasionStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7f20
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianInvasionStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7fc0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianInvasionStarted

namespace BarbarianRaidStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7ff0
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8170
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianRaidStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8200
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianRaidStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b82a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianRaidStarted

namespace BuildingConstructed {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_CONSTRUCT_BUILDING>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8610
void Handler(const City::Instance* city, BuildingTypes building, int, bool originalConstruction) {
    if (!originalConstruction || !Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (!row || row->IsInternalOnly()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_BUILDING");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(building)) <= static_cast<int>(Context::Globals::GetPlayer(city->GetOwner()).GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8840
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBuildingConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b88d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBuildingConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8970
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BuildingConstructed

namespace CityBesieged {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_CITY_BESIEGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8ca0
void Handler(const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8dc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBesieged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8e50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBesieged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8ef0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityBesieged

namespace CityFounded {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_FOUND_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8f20
void Handler(const City::Instance* newCity, bool copiedCity) {
    if (copiedCity) return;
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9090
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9120
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b91c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityFounded

namespace CityLiberated {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CITY_LIBERATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b91f0
void Handler(PlayerTypes liberator, const City::Instance* liberatedCity) {
    auto* gossip = Item::Create(liberator);
    gossip->data.eOldOwner = liberatedCity->GetOwner();
    gossip->data.newCityID = liberatedCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityLiberated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityLiberated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b94b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityLiberated

namespace CityRazed {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b94e0
void Handler(PlayerTypes previousOwner, const City::Instance* razedCity) {
    auto* gossip = Item::Create(razedCity->GetOwner());
    gossip->data.eOtherPlayer = previousOwner;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9640
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityRazed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b96d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityRazed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9770
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityRazed

namespace ConquerCity {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b9a90
void Handler(PlayerTypes oldOwner, const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.eOldOwner = oldOwner;
    gossip->data.newCityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9cd0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityConquered.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9d60
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityConquered.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9e00
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ConquerCity

namespace DistrictConstructed {

using Item = OccurrenceInstance<CityDistrictData, GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba9c0
void Handler(const District::Instance* district, bool originalConstruction) {
    if (!originalConstruction) return;
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (!Context::Globals::GetPlayer(district->GetCity()->GetOwner()).IsMajor()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsInternalOnly()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsCityCenter()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_DISTRICT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(district->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(district->GetCity()->GetOwner()).GetEra()) - definition->GetErasUntilObsolete()) return;
    auto* gossip = Item::Create(district->GetCity()->GetOwner());
    gossip->data.cityID = district->GetCityID();
    gossip->data.eDistrict = district->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bac30
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDistrictConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bacc0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDistrictConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bad60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DistrictConstructed

namespace PoweredCity {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_POWERED_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bdc70
void Handler(const City::Instance* city, bool firstTime) {
    if (!firstTime) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdde0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityPowerChanged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bde70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityPowerChanged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdf10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PoweredCity

namespace ProjectStarted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_PROJECT_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bdf40
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->GetMaxPlayerInstances().IsValid()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be0d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectStartedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be160
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectStartedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be200
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ProjectStarted

namespace SpaceRaceProjectCompleted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf410
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->IsSpaceRace()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf590
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectAdvancedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf620
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectAdvancedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf6c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpaceRaceProjectCompleted

namespace WonderStarted {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_WONDER_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c36d0
void Handler(const City::Instance* city, BuildingTypes building) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWonderStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c38f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWonderStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c3990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WonderStarted

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace BeachResortCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_BEACH_RESORT_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b82d0
void Handler(Map::Plot::Instance* plot, const ImprovementInitializationParameters& params) {
    const auto* resort = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_BEACH_RESORT"));
    if (resort && static_cast<uint>(params.m_eType) != resort->GetCollectionIndex()) return;
    auto* gossip = Item::Create(plot->GetOwner());
    gossip->data.kCoord = plot->GetLocation();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b84b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8540
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b85e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BeachResortCreated

namespace CulturevateCivic {

using Item = OccurrenceInstance<PlayerCivicData, GossipTypes::GOSSIP_CULTUREVATE_CIVIC>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b9e30
void Handler(const Player::Instance* player, CivicTypes civic) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_CULTUREVATE_CIVIC");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetCivicDefinitions().At(static_cast<uint>(civic));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eCivic = civic;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba010
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCivicCulturevated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba0a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCivicCulturevated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba140
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CulturevateCivic

namespace EraChanged {

using Item = OccurrenceInstance<PlayerEraData, GossipTypes::GOSSIP_ERA_CHANGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb5f0
void Handler(PlayerTypes player, EraTypes oldEra, EraTypes newEra) {
    auto* gossip = Item::Create(player);
    gossip->data.eOldEra = oldEra;
    gossip->data.eNewEra = newEra;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerChangeEra.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb7d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerChangeEra.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace EraChanged

namespace NationalParkCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc690
void Handler(PlayerTypes player, PlotCoord coord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.kCoord = coord;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc850
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnNationalParkConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc8e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnNationalParkConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc980
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NationalParkCreated

namespace NaturalWonderFound {

using Item = OccurrenceInstance<PlayerFeatureData, GossipTypes::GOSSIP_FIND_NATURAL_WONDER>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc9b0
void Handler(PlayerTypes player, FeatureTypes feature, PlotCoord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eFeature = feature;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bcb00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFindWonder.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcb90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFindWonder.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcc30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NaturalWonderFound

namespace RandomEvent {

using Item = OccurrenceInstance<RandomEventData, GossipTypes::GOSSIP_RANDOM_EVENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bedc0
void Handler(RandomEventTypes event, PlayerTypes player, uint tiles, uint population, uint units) {
    // Population counts double.
    const double damage = tiles * 0.5 + population + units;
    if (!(damage > Context::Globals::GetParameters()->WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN())) return;
    auto* gossip = Item::Create(player);
    gossip->data.eEvent = event;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bef60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerHitByRandomEvent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29beff0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerHitByRandomEvent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf090
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RandomEvent

namespace RelicReceived {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_RELIC_RECEIVED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be230
void Handler(PlayerTypes player, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnRelicReceived.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnRelicReceived.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be4b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RelicReceived

namespace ResearchedTech {

using Item = OccurrenceInstance<PlayerTechData, GossipTypes::GOSSIP_RESEARCH_TECH>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bea80
void Handler(Player::Instance* player, TechTypes tech) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_RESEARCH_TECH");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(tech));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eTech = tech;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bec60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnTechnologyResearched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29becf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnTechnologyResearched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bed90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchedTech

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace LaunchingAttack {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ATTACK_LAUNCHED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc110
void Handler(const Player::Instance& player, PlayerTypes opponent, const char*) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc2a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginMilitaryOperation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc330
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginMilitaryOperation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc3d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LaunchingAttack

namespace VictoryStrategyChanged {

using Item = OccurrenceInstance<StrategyData, GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c27e0
void Handler(const Player::Instance& player, int strategy, bool started) {
    if (!player.IsMajor()) return;
    Utilities::MakeHash("GOSSIP_WAR_PREPARATION");
    Utilities::MakeHash("GOSSIP_ATTACK_LAUNCHED");
    const auto* definition = Definitions::GetStrategyDefinitions().At(static_cast<uint>(strategy));
    if (!definition || !definition->GetVictoryReference()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.iStrategy = definition->GetCollectionIndex();
    gossip->data.bStarted = started;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2a10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiStrategyChange.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2aa0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiStrategyChange.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2b40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace VictoryStrategyChanged

namespace WarPreparation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_WAR_PREPARATION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c33e0
void Handler(const Player::Instance& player, PlayerTypes opponent) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3570
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginWarPreparation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3600
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginWarPreparation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c36a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WarPreparation

} // namespace GameCore::Game::Gossip

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace InquisitionLaunched {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_INQUISITION_LAUNCHED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc400
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc530
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnInquisitionLaunched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc5c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnInquisitionLaunched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc660
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace InquisitionLaunched

namespace NewReligiousMajority {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bcf70
void Handler(City::Instance* city, ReligionTypes, ReligionTypes newReligion) {
    if (newReligion == ReligionTypes::NO_RELIGION) return;
    const auto& owner = Context::Globals::GetPlayer(city->GetOwner());
    if (owner.GetReligion().GetReligionInMajorityOfCities() != newReligion) return;
    // Only report the city that made the majority.
    if ((owner.GetStats().GetNumMyCitiesFollowingSpecificReligion(newReligion) - 1) > owner.GetStats().GetNumCities() / 2) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eReligion = newReligion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd180
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityChangesReligion.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd210
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityChangesReligion.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd2b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NewReligiousMajority

namespace PantheonCreated {

using Item = OccurrenceInstance<PlayerBeliefData, GossipTypes::GOSSIP_CREATE_PANTHEON>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd2e0
void Handler(PlayerTypes player, BeliefTypes belief) {
    auto* gossip = Item::Create(player);
    gossip->data.eBelief = belief;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd410
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPantheonFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd4a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPantheonFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd540
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PantheonCreated

namespace ReligionFounded {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_FOUND_RELIGION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be4e0
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be660
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnReligionFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be6f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnReligionFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be790
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ReligionFounded

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip::RockConcert {

using Concert = OccurrenceInstance<RockConcertData, GossipTypes::GOSSIP_ROCK_CONCERT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf0c0
void Handler(Unit::Instance* band, PlotCoord location, int, RockBandResultTypes result) {
    const auto owner = Context::Globals::GetMap()->GetPlot(location)->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return;

    auto* item = Concert::Create(owner);
    item->data.eBandPlayer = band->GetOwner();
    item->data.szBandName = band->GetExperience().GetVeteranName().c_str();
    item->data.eResult = result;
    item->data.cityID = Context::Globals::GetMap()->GetPlot(location)
                            ->GetCityAttributes().GetOwningCity().GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(item));
}

// Linux XP2 RVA 0x29bf2b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitTourismBomb.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf340
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitTourismBomb.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf3e0
void Register(Manager& manager) {
    manager.RegisterType(Concert::GetInstanceType(), &Concert::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GameCore::Game::Gossip::RockConcert

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace SpyBreachDam {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_BREACH_DAM>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf6f0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyBreachDam.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf9c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyBreachDam.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfa60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyBreachDam

namespace SpyCaptured {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bfa90
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bfc60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyCaptured.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bfcf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyCaptured.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfd90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyCaptured

namespace SpyDisruptRocketry {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bfdc0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0000
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyDisruptRocketry.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0090
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyDisruptRocketry.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0130
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyDisruptRocketry

namespace SpyFomentUnrest {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_FOMENT_UNREST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0160
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c03a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyFomentUnrest.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0430
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyFomentUnrest.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c04d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyFomentUnrest

namespace SpyGreatWorkHeist {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0500
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyGreatWorkHeist.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c07d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyGreatWorkHeist.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyGreatWorkHeist

namespace SpyNeutralizeGovernor {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c08a0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0ae0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyNeutralizeGovernor.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0b70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyNeutralizeGovernor.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0c10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyNeutralizeGovernor

namespace SpyRecruitPartisans {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0c40
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0e80
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyRecruitPartisans.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0f10
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyRecruitPartisans.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0fb0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyRecruitPartisans

namespace SpySabotageProduction {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0fe0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1220
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySabotageProduction.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c12b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySabotageProduction.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1350
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySabotageProduction

namespace SpySiphonFunds {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1380
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c15c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySiphonFunds.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1650
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySiphonFunds.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c16f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySiphonFunds

namespace SpyStealTechBoost {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1720
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1960
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyStealTechBoost.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c19f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyStealTechBoost.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1a90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyStealTechBoost

} // namespace GameCore::Game::Gossip
