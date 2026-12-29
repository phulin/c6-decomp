#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <algorithm>
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaKudos/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaWarning/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Allied/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AnarchyBegins/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BeachResortCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityStateInfluence/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CulturevateCivic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DeclaredFriendship/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Delegation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Denounced/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWMade/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Embassy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/EraChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GovernmentChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/InquisitionLaunched/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NationalParkCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NaturalWonderFound/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NewReligiousMajority/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PantheonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PolicyEnacted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RandomEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RelicReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ReligionFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchAgreement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchedTech/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RockConcert/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyBreachDam/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyDisruptRocketry/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyGreatWorkHeist/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyRecruitPartisans/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySabotageProduction/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySiphonFunds/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyStealTechBoost/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeDeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeRenege/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Reconstruction/src/GameCore/Definition/CivilizationCitizenNames.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x29b0fb0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::TurnVisibility& value) {
    stream << CurrentVersion;
    stream << value.GetTurn();
    stream << value.GetViewingPlayer();
    stream << value.GetViewedPlayer();
    stream << static_cast<int>(value.GetVisibility());
    stream << value.GetSource();
    stream << value.GetSourceNameIndex();
    return stream;
}

// Linux XP2 RVA 0x29b1070
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::TurnVisibility& value) {
    int version;
    stream >> version;
    const int sources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions().GetCount();
    int field;
    stream >> field;
    value.SetTurn(field);
    stream >> field;
    value.SetViewingPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetViewedPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetVisibility(static_cast<GameCore::DiplomaticVisibilityTypes>(field));
    if (version < 2) {
        stream >> field;
        if (field < sources) value.SetSource(static_cast<GameCore::DiplomaticVisibilitySources>(field));
    } else {
        GameCore::DiplomaticVisibilitySources source;
        stream >> source;
        value.SetSource(source);
    }
    stream >> field;
    value.SetSourceNameIndex(field);
    return stream;
}

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_gossipItems;
    stream << value.m_turnVisibilities;
    stream << value.m_queuedGossips;
    return stream;
}

// Linux XP2 RVA 0x29b11c0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Gossip::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    writeTo.m_gossipItems.clear();
    writeTo.m_turnVisibilities.edit().clear();
    loadFrom >> writeTo.m_gossipItems;
    loadFrom >> writeTo.m_turnVisibilities;
    ReadVersioned(loadFrom, writeTo.m_queuedGossips, iVersion, 3, writeTo.m_queuedGossips);

    GameCore::Game::Gossip::OccurrenceList tempQueuedGossips(writeTo.m_queuedGossips);
    writeTo.m_queuedGossips.clear();
    for (auto& gossip : tempQueuedGossips) {
        auto gossipItem = std::find_if(
            writeTo.m_gossipItems.begin(), writeTo.m_gossipItems.end(),
            [&gossip](const std::shared_ptr<GameCore::Game::Gossip::Occurrence>& item) {
                return gossip->m_eType == item->m_eType &&
                       gossip->m_iGameTurn == item->m_iGameTurn &&
                       gossip->m_eViewedPlayer == item->m_eViewedPlayer;
            });
        if (!(gossipItem != writeTo.m_gossipItems.end())) continue;
        writeTo.m_queuedGossips.push_back(*gossipItem);
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameCore::Game::Gossip {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29b2c60
GameCore::Game::Gossip::Occurrence * Manager::CreateOccurrence(GameCore::GossipTypes type) {
    const auto it = m_kRegisteredHandlers.find(type);
    if (it != m_kRegisteredHandlers.end()) {
        return (*it).second.m_pCreate();
    }
    return nullptr;
}

// Linux XP2 RVA 0x29b13d0
const GameCore::Game::Gossip::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29b13f0
GameCore::Game::Gossip::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29b1410
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29b1490
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_GossipManager.cpp"),
        0x7e, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x29b1500
Manager::Manager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("GameGossipManager"), AutoVariable::GetSyncManager()),
      m_kRegisteredHandlers(eastl::allocator("EASTL hash_map")),
      m_turnStartHandle(),
      m_queuedGossips(),
      m_emptyVisibility(),
      m_gossipItems(),
      m_turnVisibilities(AutoVariableString("m_turnVisibilities"), m_syncArchive) {
#ifndef C6_HEADLESS
    AgendaKudos::Register(*this);
    AgendaWarning::Register(*this);
    Allied::Register(*this);
    AnarchyBegins::Register(*this);
    ArtifactExtracted::Register(*this);
    BarbarianInvasionStarted::Register(*this);
    BarbarianRaidStarted::Register(*this);
    BeachResortCreated::Register(*this);
    BuildingConstructed::Register(*this);
    CampDestroyed::Register(*this);
    CityBesieged::Register(*this);
    CityFounded::Register(*this);
    CityLiberated::Register(*this);
    CityRazed::Register(*this);
    CityStateInfluence::Register(*this);
    ConquerCity::Register(*this);
    CulturevateCivic::Register(*this);
    DeclaredFriendship::Register(*this);
    Delegation::Register(*this);
    Denounced::Register(*this);
    DistrictConstructed::Register(*this);
    DOWMade::Register(*this);
    DOWReceived::Register(*this);
    Embassy::Register(*this);
    EraChanged::Register(*this);
    GovernmentChanged::Register(*this);
    GreatPersonCreated::Register(*this);
    InquisitionLaunched::Register(*this);
    LandUnitPromoted::Register(*this);
    LaunchingAttack::Register(*this);
    NationalParkCreated::Register(*this);
    NaturalWonderFound::Register(*this);
    NavalUnitPromoted::Register(*this);
    NewReligiousMajority::Register(*this);
    PantheonCreated::Register(*this);
    Pillage::Register(*this);
    PolicyEnacted::Register(*this);
    PoweredCity::Register(*this);
    ProjectStarted::Register(*this);
    RandomEvent::Register(*this);
    RelicReceived::Register(*this);
    ReligionFounded::Register(*this);
    ResearchAgreement::Register(*this);
    ResearchedTech::Register(*this);
    RockConcert::Register(*this);
    SpaceRaceProjectCompleted::Register(*this);
    SpyBreachDam::Register(*this);
    SpyDisruptRocketry::Register(*this);
    SpyGreatWorkHeist::Register(*this);
    SpyRecruitPartisans::Register(*this);
    SpySabotageProduction::Register(*this);
    SpySiphonFunds::Register(*this);
    SpyStealTechBoost::Register(*this);
    TradeDeal::Register(*this);
    TradeRenege::Register(*this);
    SettlerCreated::Register(*this);
    UnitCreated::Register(*this);
    VictoryStrategyChanged::Register(*this);
    WarPreparation::Register(*this);
    WMDCityStrike::Register(*this);
    WMDStrike::Register(*this);
    WonderStarted::Register(*this);
#endif
}

// Linux XP2 RVA 0x29b1910
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_GOSSIP).GetBits());
    m_gossipItems.clear();
    m_queuedGossips.clear();
    m_turnVisibilities.edit().clear();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x29b1990
void Manager::SubscribeToSignals() {
    for (auto itr = m_kRegisteredHandlers.begin(); itr != m_kRegisteredHandlers.end(); ++itr) {
        (*itr).second.m_pSubscribe();
    }
    m_turnStartHandle = GameCore::Game::GetInstance().GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x29b2e70
        [this](GameCore::Player::Instance * pkPlayer) {
            OnTurnStart(pkPlayer);
        });
}

// Linux XP2 RVA 0x29b1aa0
void Manager::Uninitialize() {
    m_syncArchive.SetID(0xffffffff);
    UnsubscribeToSignals();
}

// Linux XP2 RVA 0x29b1ac0
void Manager::UnsubscribeToSignals() {
    for (auto itr = m_kRegisteredHandlers.begin(); itr != m_kRegisteredHandlers.end(); ++itr) {
        (*itr).second.m_pUnsubscribe();
    }
    if (GameCore::Game::IsInstanced()) {
        GameCore::Game::GetInstance().GetSignals().OnPlayerTurnStarted.Unsubscribe(m_turnStartHandle);
    }
}

// Linux XP2 RVA 0x29b1b80
void Manager::Reset() {
    GameCore::Game::IInstance * pkParent = m_pkParent;
    Uninitialize();
    Initialize(pkParent);
}

// Linux XP2 RVA 0x29b1bb0
void Manager::AddTurnVisibility(GameCore::Game::Gossip::TurnVisibility kTurnRecord) {
    const auto & kSources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto & mostRecent = GetMostRecent(kTurnRecord.GetViewingPlayer(), kTurnRecord.GetViewedPlayer());
    if (mostRecent.GetSource() == kTurnRecord.GetSource() &&
        mostRecent.GetVisibility() == kTurnRecord.GetVisibility()) {
        return;
    }

    int iNameIndex;
    if (kTurnRecord.GetSource() != static_cast<GameCore::DiplomaticVisibilitySources>(-1) &&
        kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->IsSpy()) {
        iNameIndex = GameCore::Context::Globals::GetPlayer(kTurnRecord.GetViewingPlayer())
            .GetEspionage().GetSpyNameIndex(kTurnRecord.GetViewedPlayer());
        kTurnRecord.SetSourceNameIndex(iNameIndex);
    } else {
        GameCore::DiplomaticSourceTypes eNameType = static_cast<GameCore::DiplomaticSourceTypes>(0);
        if (kTurnRecord.GetSource() != static_cast<GameCore::DiplomaticVisibilitySources>(-1)) {
            if (kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->GetPrereqTechReference() ||
                kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->GetTraitReference()) {
                auto aList = GameCore::Context::Globals::GetPlayer(kTurnRecord.GetViewingPlayer())
                    .GetDiplomacy().GetDynamicVisibility(kTurnRecord.GetSource());
                for (auto & kItem : aList) {
                    if (kItem.m_eSource == kTurnRecord.GetSource()) {
                        eNameType = kItem.m_eSourceType;
                    }
                }
            }
        }
        iNameIndex = ChooseNewSource(kTurnRecord.GetViewingPlayer(), eNameType);
    }
    if (kTurnRecord.GetVisibility() >= 1) {
        kTurnRecord.SetSourceNameIndex(iNameIndex);
    }
    m_turnVisibilities.edit().push_back(kTurnRecord);
    GameCore::Context::Globals::GetGame()->GetSignals().OnDiplomaticVisibilityChanged.Dispatch(
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewingPlayer()),
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewedPlayer()));
}

// Linux XP2 RVA 0x29b1f60
void Manager::OnTurnStart(const GameCore::Player::Instance *) {
    const auto & kGossipDefinitions = GameCore::Definitions::GetGossipDefinitions();
    if (m_queuedGossips.size() != 0) {
        for (GameCore::Player::Instance * const & majorCiv :
             GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
            GameCore::Game::Gossip::OccurrenceList aGossips;
            for (GameCore::Game::Gossip::OccurrenceRef pkOccurrence : m_queuedGossips) {
                const GameCore::PlayerTypes otherPlayer = pkOccurrence->GetOtherPlayer();
                if (pkOccurrence->m_eViewedPlayer != majorCiv->GetID() &&
                    otherPlayer != majorCiv->GetID()) {
                    GameCore::Game::Gossip::TurnVisibility kVis(
                        GetMostRecent(majorCiv->GetID(), pkOccurrence->m_eViewedPlayer));
                    if (otherPlayer != GameCore::PlayerTypes::NO_PLAYER) {
                        const auto & otherPlayerVis = GetMostRecent(majorCiv->GetID(), otherPlayer);
                        if (otherPlayerVis.GetVisibility() > kVis.GetVisibility()) {
                            kVis = otherPlayerVis;
                        }
                    }
                    if (kVis.GetVisibility() != -1) {
                        const auto * pkDef = kGossipDefinitions.Find(static_cast<unsigned>(pkOccurrence->m_eType));
                        if (pkDef && kVis.GetVisibility() >= pkDef->GetVisibilityLevel()) {
                            aGossips.push_back(pkOccurrence);
                            pkOccurrence->SendGossipToAi(*majorCiv);
                        }
                    }
                }
            }
            if (aGossips.size() != 0) {
                aGossips.sort(
                    // Linux XP2 RVA 0x29b3060
                    [majorCiv](const GameCore::Game::Gossip::OccurrenceRef & pkLeft,
                    const GameCore::Game::Gossip::OccurrenceRef & pkRight) {
                    const auto & kDefinitions = GameCore::Definitions::GetGossipDefinitions();
                    const auto & kDiplomacy = majorCiv->GetDiplomacy();
                    if (kDefinitions.Find(static_cast<unsigned>(pkLeft->m_eType))->GetVisibilityLevel() >
                        kDefinitions.Find(static_cast<unsigned>(pkRight->m_eType))->GetVisibilityLevel()) {
                        return true;
                    }
                    if (kDefinitions.Find(static_cast<unsigned>(pkLeft->m_eType))->GetVisibilityLevel() ==
                        kDefinitions.Find(static_cast<unsigned>(pkRight->m_eType))->GetVisibilityLevel()) {
                        return kDiplomacy.GetNumGossipReports(pkLeft->m_eViewedPlayer, pkLeft->m_eType) <
                            kDiplomacy.GetNumGossipReports(pkRight->m_eViewedPlayer, pkRight->m_eType);
                    }
                    return false;
                    });
                SendGossip(majorCiv->GetID(), aGossips.front());
            }
        }
        m_queuedGossips.clear();
    }
}

// Linux XP2 RVA 0x29b2c10
void Manager::RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate,
                           GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe,
                           GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe) {
    m_kRegisteredHandlers[eType] = RegistrationEntry(pCreate, pSubscribe, pUnsubscribe);
}

// Linux XP2 RVA 0x29b25d0
void Manager::AddGossipItem(OccurrenceRef item) {
    if (m_turnVisibilities.get().size() == 0) return;
    item->m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_gossipItems.push_back(item);
    ReportGossip(item);
}

// Linux XP2 RVA 0x29b2670
void Manager::ReportGossip(OccurrenceRef item) {
    const auto& definitions = Definitions::GetGossipDefinitions();
    const auto other = item->GetOtherPlayer();
    for (Player::Instance* const& major : Player::Manager::GetInstance().GetAliveMajors()) {
        // The better view of the two players the gossip is about.
        TurnVisibility visibility = GetMostRecent(major->GetID(), item->m_eViewedPlayer);
        if (other != PlayerTypes::NO_PLAYER) {
            const auto& otherVisibility = GetMostRecent(major->GetID(), other);
            if (otherVisibility.GetVisibility() > visibility.GetVisibility()) visibility = otherVisibility;
        }
        const auto* definition = definitions.Find(static_cast<uint>(item->m_eType));
        if (definition && visibility.GetVisibility() >= definition->GetVisibilityLevel()
            && item->m_eViewedPlayer != major->GetID() && item->GetOtherPlayer() != major->GetID()) {
            if (definition->IsFilter()) {
                m_queuedGossips.push_back(item);
                return;
            }
            SendGossip(major->GetID(), item);
        }
    }
}

// Linux XP2 RVA 0x29b2420
void Manager::SendGossip(PlayerTypes player, const OccurrenceRef item) {
#ifndef C6_HEADLESS
    TurnVisibility visibility = GetMostRecent(player, item->m_eViewedPlayer);
    if (visibility.GetViewedPlayer() == PlayerTypes::NO_PLAYER && item->GetOtherPlayer() != PlayerTypes::NO_PLAYER) {
        visibility = GetMostRecent(player, item->GetOtherPlayer());
        visibility.SetViewedPlayer(item->m_eViewedPlayer);
    }

    auto& diplomacy = Context::Globals::EditPlayer(player).EditDiplomacy();
    if (diplomacy.HasMet(item->m_eViewedPlayer)) diplomacy.IncrementGossipReports(item->m_eViewedPlayer, item->m_eType);
    if (diplomacy.HasMet(item->GetOtherPlayer())) diplomacy.IncrementGossipReports(item->GetOtherPlayer(), item->m_eType);

    Localization::String message;
    if (FormatGossip(message, item, visibility)) {
        const auto* definition = Definitions::GetGossipDefinitions().Find(static_cast<uint>(item->m_eType));
        const auto type = static_cast<GossipTypes>(definition->GetGossipTypeHash());
        Reporting::Status::Send(Reporting::Status::StatusTypes::GOSSIP, 0, player, type, message);
    }
#endif
}

// Linux XP2 RVA 0x29b2840
bool Manager::FormatGossip(Localization::String& result, const OccurrenceRef item, const TurnVisibility& visibility) const {
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewingPlayer())) return false;
    const auto* viewer = civilizations.Find(static_cast<uint>(
        Context::Globals::GetContext()->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(visibility.GetViewingPlayer())).GetCivilizationTypeID()));
    if (!viewer) return false;
    const auto& citizens = viewer->GetCitizenNameCollection();
    const auto& sources = Definitions::GetDiplomaticVisibilitySourceDefinitions();

    const char* text = nullptr;
    Localization::String source;
    if (visibility.GetSource() == DiplomaticVisibilitySources(-1)) {
        source = Localization::Lookup("LOC_GOSSIP_SOURCE_RUMOR");
    } else {
        if (const auto* definition = sources.Find(static_cast<uint>(visibility.GetSource()))) {
            text = definition->GetGossipString();
            if (text) {
                source = Localization::Lookup(text);
                if (sources.At(static_cast<uint>(visibility.GetSource()))->IsFromCitizen()) {
                    if (visibility.GetSourceNameIndex() < 0
                        || static_cast<uint>(visibility.GetSourceNameIndex()) >= citizens.GetCount()) return false;
                    source << citizens.At(static_cast<uint>(visibility.GetSourceNameIndex()))->GetCitizenName();
                }
            }
        }
    }

    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewedPlayer())) return false;
    Localization::String civilization;
    const auto viewedType =
        Context::Globals::GetContext()->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(visibility.GetViewedPlayer())).GetCivilizationTypeID();
    const auto* viewed = civilizations.Find(static_cast<uint>(viewedType));
    if (!viewed) return false;
    civilization = viewed->GetName();
    const auto& player = Context::Globals::GetPlayer(visibility.GetViewedPlayer());
    Localization::String description;
    if (item->GetDescription(description, player, civilization)) {
        result = Localization::Lookup("LOC_GOSSIP_FULL_STRING");
        result << source;
        result << description;
        return true;
    }
    return false;
}

} // namespace GameCore::Game::Gossip

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Gossip {
Manager::~Manager() = default;
}

// Linux XP2 RVA 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29b2cd0
AutoVariableString & operator<<(AutoVariableString & out, const GameCore::Game::Gossip::Occurrence & event) {
    out += event.toString();
    return out;
}

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b1e10
const GameCore::Game::Gossip::TurnVisibility & Manager::GetMostRecent(
    GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const {
    if (eViewedPlayer != eViewingPlayer) {
        const auto & kTurnVisibilities = m_turnVisibilities.get();
        for (auto it = kTurnVisibilities.rbegin(); it != kTurnVisibilities.rend(); ++it) {
            if (it->GetViewingPlayer() == eViewingPlayer && it->GetViewedPlayer() == eViewedPlayer) {
                return *it;
            }
        }
    }
    return m_emptyVisibility;
}

// Linux XP2 RVA 0x29b1ef0
int Manager::ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType) {
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto kRandom = fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance,
        unsigned short, const char *, unsigned short>(pGame, &GameCore::Game::Instance::GetRandNum);
    return GameCore::Context::Globals::GetPlayer(ePlayer).EditNameManager().GetNextCitizenNameIndex(
        &kRandom, eSourceType);
}

} // namespace GameCore::Game::Gossip
