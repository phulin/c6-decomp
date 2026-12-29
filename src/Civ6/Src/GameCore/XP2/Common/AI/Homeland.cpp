#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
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
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include <algorithm>
#include <utility>

namespace GameCore::AI {
inline bool HomelandAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (unitDef->IsMakeTradeRoute() || (*it)->IsDelayedDeath()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        } else if ((*it)->GetDefinition()->IsSpy()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        }
    }

    return availableUnits.size() > 0;
}
}

namespace GameCore::AI {
extern MoveType MOVE_ATTACK_CIVILIANS;
extern MoveType MOVE_EXPLORE;
extern MoveType MOVE_END_TURN;
extern MoveType MOVE_FIRST_TURN_SETTLER;
extern MoveType MOVE_GREAT_PERSON;
extern MoveType MOVE_GATHER_GOODY_HUT;
extern MoveType MOVE_MISSIONARIES;
extern MoveType MOVE_PLUNDER_TRADER;
extern MoveType MOVE_PROMOTE_UNIT;
extern MoveType MOVE_RELIGIOUS_COMBAT;
extern MoveType MOVE_RELIGIOUS_HEAL;
extern MoveType MOVE_ROCKBAND;
extern MoveType MOVE_TO_SAFETY;
extern MoveType MOVE_FOUND_NATIONAL_PARK;
extern MoveType MOVE_WANDER;
extern MoveType MOVE_ATTACK_SUPPORT_FORMATION;
extern MoveType MOVE_BUILDER_OUTSIDE_RING;
extern AiTargetType TARGET_TRADER;
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_GOODY_HUT;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
}

// Linux XP2 RVA 0x2134c00
GameCore::AI::Homeland::Homeland()
    : m_syncArchive(*this, AutoVariableString("AI::Homeland"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_pPlayer(nullptr),
      m_controlId(AutoVariableString("m_controlId"), m_syncArchive,
                  GameCore::INVALID_ID, false),
      m_callbacks(this),
      m_priority(AutoVariableString("m_priority"), m_syncArchive,
                 static_cast<Control::ControlPriority>(0), false),
      m_additionalPriority(AutoVariableString("m_additionalPriority"), m_syncArchive,
                           static_cast<Control::ControlPriority>(-1), false),
      m_prioritizedMoves(AutoVariableString("m_prioritizedMoves"), m_syncArchive) {}

namespace GameCore::AI {

// Linux XP2 RVA 0x2135460
void Homeland::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::HOMELAND_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2134910
void Homeland::Read(Serialization::IStream & stream) {
    unsigned int version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    stream >> m_controlId;
    Serialization::EnumFromStream(stream, m_additionalPriority.edit());
    stream >> m_prioritizedMoves;
    if (m_controlId != GameCore::INVALID_ID) {
        GameCore::AI::Control::Instance * controller =
            m_pPlayer->GetAiControlManager().Find(m_controlId.get());
        controller->Initialize(m_controlId.get(), &m_callbacks);
    }

    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Homeland::DoTurnActivate));
    m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot(this, &Homeland::DoTurn));
    m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
        Message::Slot(this, &Homeland::DoTurnEnd));
    InitArchive();
}

// Linux XP2 RVA 0x2134f20
bool Homeland::Initialize(GameCore::Player::Instance * pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        if (GlobalAi::HasAiPersonality(pPlayer)) {
            const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(pPlayer);
            if (type != static_cast<GameCore::LeaderTypes>(-1)) {
                const GameCore::Definition::Leader * leader =
                    Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type));
                const char * leaderName = leader->GetLeaderType();
                m_prioritizedMoves.edit().Initialize(
                    leaderName, pPlayer->GetCivilizationType(), MoveListType::HOMELAND_MOVE_LIST,
                    pPlayer->GetHandicap());
            }
            m_prioritizedMoves.edit().Update();
        }
        GameCore::AI::Control::Instance * controller =
            m_pPlayer->GetAiControlManager().CreateController(&m_callbacks);
        if (controller) {
            controller->SetRunPriority(GameCore::AI::Control::ControlPriority::CP_DEFAULT_PRIORITY);
            m_controlId = controller->GetID();
        }
        m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
            Message::Slot(this, &Homeland::DoTurnActivate));
        m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
            Message::Slot(this, &Homeland::DoTurn));
        m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
            Message::Slot(this, &Homeland::DoTurnEnd));
        m_additionalPriority = GameCore::AI::Control::ControlPriority::CP_INVALID_PRIORITY;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2135330
bool Homeland::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    if (m_priority == priority || m_additionalPriority == priority) {
        if (!m_pPlayer->IsHuman()) {
            RecruitUnits();
            AssignMoves();
        }
    }
    return true;
}

// Linux XP2 RVA 0x21355c0
void Homeland::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    HomelandAiRecruiter recruiter;
    m_pPlayer->GetAiControlManager().RecruitUnits(
        static_cast<GameCore::AI::Control::ControlPriority>(3), m_controlId.get(), &recruiter, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2135390
void Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority) {
    GameCore::IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    for (GameCore::IdList::iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (unit) unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2135230
void Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (!(m_priority == priority) || !firstActivation) return;
    const auto& moves = m_prioritizedMoves.get();
    if (!m_pPlayer->IsBarbarian() &&
        std::find_if(moves.begin(), moves.end(), [](const Move& move) {
            return move.GetType() == MOVE_FIRST_TURN_SETTLER;
        }) != moves.end() && m_pPlayer->GetCities().GetList().Size() == 0) {
        m_additionalPriority = static_cast<GameCore::AI::Control::ControlPriority>(3);
    } else {
        m_additionalPriority = static_cast<GameCore::AI::Control::ControlPriority>(-1);
    }
    EstablishPriorities();
}

// Linux XP2 RVA 0x2135640
void Homeland::AssignMoves() {
    const int release = m_pPlayer->GetTargets().GetReleaseTurn();
    const auto& moves = m_prioritizedMoves.get();
    for (auto it = moves.begin(); it != moves.end(); ++it) {
        m_currentMoves.clear();
        const MoveType currentMove = it->GetType();
        if (currentMove == MOVE_ATTACK_CIVILIANS) PlotUnescortedCivilianAttackMoves();
        else if (currentMove == MOVE_EXPLORE) PlotExplorerMoves(GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() >= release);
        else if (currentMove == MOVE_END_TURN) PlotEndTurnMoves();
        else if (currentMove == MOVE_FIRST_TURN_SETTLER) PlotFirstTurnSettlerMoves();
        else if (currentMove == MOVE_GREAT_PERSON) PlotGreatPersonMoves();
        else if (currentMove == MOVE_GATHER_GOODY_HUT) PlotGoodyHutMoves();
        else if (currentMove == MOVE_MISSIONARIES) PlotMissionaryMoves();
        else if (currentMove == MOVE_PLUNDER_TRADER) PlotPlunderTraderMoves();
        else if (currentMove == MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (currentMove == MOVE_RELIGIOUS_COMBAT) PlotReligiousCombatMoves();
        else if (currentMove == MOVE_RELIGIOUS_HEAL) PlotReligiousHealMoves();
        else if (currentMove == MOVE_ROCKBAND) PlotRockbandMoves();
        else if (currentMove == MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (currentMove == MOVE_FOUND_NATIONAL_PARK) PlotFoundNationalPark();
        else if (currentMove == MOVE_WANDER) PlotWanderMoves();
        else if (currentMove == MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (currentMove == MOVE_BUILDER_OUTSIDE_RING) PlotBuilderResourceGrab();
    }
}

// Linux XP2 RVA 0x2136150
void Homeland::PlotFirstTurnSettlerMoves() {
    HomelandUnit order;
    const auto& units = GameCore::Definitions::GetUnitDefinitions();
    if (m_pPlayer->GetCities().GetList().Size() == 0) {
        GameCore::Interfaces::ILogFile1* log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
            GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
            if (!unit || unit->IsHuman()) continue;
            if (!units.At(static_cast<unsigned>(unit->GetType()))->IsFoundCity()) continue;
            const GameCore::AI::GrandStrategic& strategicAi = m_pPlayer->GetGrandStrategicAI();
            const GameCore::AI::Planning::Instance* const& unitPlanning = unit->GetAiPlanner();
            GameCore::PlotCoord bestSpot;
            GameCore::FixedPoint bestScore{0};
            const GameCore::Map::Plot::Instance* const plot = unit->GetPlot();
            const bool waterUnit = plot && plot->IsWater();
            for (const auto& location : *unitPlanning) {
                if (location.NumTurns > 1) continue;
                const GameCore::FixedPoint score = strategicAi.GetSettleScoreFor(location.ReachablePosition);
                if (score > bestScore) {
                    bestScore = score;
                    bestSpot = location.ReachablePosition;
                }
            }
            if (waterUnit) strategicAi.GetBestSettleLocation(bestSpot, GameCore::PlotCoord{});
            if (bestSpot.IsValid()) {
                order.SetID(*it);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                    bestSpot.x, bestSpot.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
            }
            if (bestSpot.IsValid() || GameCore::City::Placement::IsValidFoundLocation(
                    unit->GetOwner(), unit->GetLocation())) {
                order.SetID(*it);
                order.SetMarkComplete(true);
                GameCore::Unit::Operations::Request request;
                GameCore::Unit::Operations::FoundCity::MakeRequest(unit->GetComponentID(), &request);
                order.SetUnitOrder(request);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d)",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: First turn settler",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned>(unit->GetType()))->GetUnitType(), unit->GetID());
                }
                continue;
            }
            GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1> randomMoves;
            randomMoves.reserve(36);
            const GameCore::Map::Instance* const map = GameCore::Context::Globals::GetMap();
            bool knowsValidLocation = false;
            for (const auto& location : *unitPlanning) {
                if (location.NumTurns <= 1) {
                    const GameCore::Map::Plot::Instance* const plot = map->GetPlot(location.ReachablePosition);
                    const int distance = map->GetPlotDistance(location.ReachablePosition, unit->GetLocation());
                    randomMoves.push_back(location.ReachablePosition,
                        plot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) ? distance * 5 : distance);
                } else if (GameCore::City::Placement::IsValidFoundLocation(unit->GetOwner(), location.ReachablePosition)) {
                    if (!knowsValidLocation) {
                        knowsValidLocation = true;
                        randomMoves.clear();
                    }
                    randomMoves.push_back(location.ReachablePosition, 100 / location.NumTurns);
                }
            }
            if (randomMoves.size() > 0) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const GameCore::PlotCoord target = randomMoves.ChooseByWeight(&fcn, "First Turn Settler Fallback");
                order.SetID(*it);
                order.SetMarkComplete(true);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "First Turn Settler Fallback",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), target.x, target.y);
                }
            }
        }
    } else {
        const GameCore::Map::Instance* const map = GameCore::Context::Globals::GetMap();
        for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
            GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
            if (!unit || unit->IsHuman() || unit->GetAIType() != static_cast<GameCore::UnitAITypes>(0)) continue;
            GameCore::PlotCoord nearestLocation;
            int bestDistance = 0;
            bool shouldMove = true;
            for (const GameCore::City::Instance& city : m_pPlayer->GetCities()) {
                const int curDistToCity = map->GetPlotDistance(unit->GetLocation(), city.GetLocation());
                const GameCore::Map::Plot::Instance* bestPlot =
                    GameCore::Unit::Placement::FindAlternateLocation(unit, city.GetLocation(), 3, false, {});
                if (!bestPlot) continue;
                const int distance = map->GetPlotDistance(city.GetLocation(), bestPlot->GetLocation());
                if (!nearestLocation.IsValid() || distance < bestDistance) {
                    nearestLocation = bestPlot->GetLocation();
                    shouldMove = distance < curDistToCity;
                    bestDistance = distance;
                }
            }
            if (nearestLocation.IsValid() && shouldMove) {
                order.SetID(*it);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                    nearestLocation.x, nearestLocation.y, 0x1000);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21377e0
void Homeland::PlotPlunderTraderMoves() {
    constexpr int TURNS_TO_PILLAGE = 1;
    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    HomelandUnit order;
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_TRADER) continue;
        const GameCore::PlotCoord& location = it->Location;
        const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
        (void)plot;
        for (unsigned int& unitId : m_CurrentTurnUnits) {
            GameCore::AI::HomelandUnit* const usedUnit = std::find_if(
                m_currentMoves.begin(), m_currentMoves.end(), [unitId](const HomelandUnit& planned) {
                    return planned.GetID() == unitId;
                });
            if (usedUnit != m_currentMoves.end()) continue;
            const GameCore::Unit::Instance* unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !unit->GetAiPlanner()) continue;
            if (!unit->GetAiPlanner()->CanReach(location, TURNS_TO_PILLAGE, false, 0, nullptr)) continue;
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "Plunder Trader", GameCore::AI::Targets::TargetName(TARGET_TRADER),
                    "?", GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned>(unit->GetType()))->GetUnitType(), unit->GetID(), 1);
            }
            GameCore::Unit::Operations::Request moveRequest;
            GameCore::Unit::Operations::MoveTo::MakeRequest(location, &moveRequest);
            order.SetID(unitId);
            order.SetMarkComplete(true);
            order.SetUnitOrder(moveRequest);
            GameCore::Unit::Commands::Request plunderRequest =
                GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest();
            order.SetUnitCommand(plunderRequest);
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2137b80
void Homeland::PlotPromotionMoves() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath() || !unit->GetExperience().CanPromote()) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "Promote",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID());
        }

        GameEffects::DatabaseUtility & databaseUtility =
            GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
        const char * const modifierQuery =
            GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
        const GameCore::Unit::Experience & experience = unit->GetExperience();
        GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
        GameCore::FixedPoint bestValue(0);
        const GameCore::FixedPoint discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
        for (auto * const & promotion : GameCore::Definitions::GetUnitPromotionDefinitions()) {
            const GameCore::UnitPromotionTypes promotionType =
                static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
            if (!experience.CanEarnPromotion(promotionType, false)) continue;
            GameEffects::ModifierDefinitionReferenceList modifiers =
                databaseUtility.GetModifierDefinitions(
                    modifierQuery, promotion->GetUnitPromotionType());
            ::Types::Vector<GameCore::AI::ModifierAnalyzer,
                            ::Types::LinearAlloc::Default<1, 0> > modifierList;
            modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
            for (const auto & mod : modifiers) {
                GameCore::AI::ModifierAnalyzer & analyzer = modifierList.emplace_back();
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                    .InitializeModifierAnalysis(mod, analyzer);
            }
            const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
                promotionType, discount, 0,
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                    GameCore::AI::ValueHorizon::SHORT), *unit, &modifierList);
            if (value > bestValue) {
                bestValue = value;
                bestPromotion = promotionType;
            }
        }
        if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
            GameCore::Unit::Commands::Request request;
            GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
            order.SetID(*it);
            order.SetMarkComplete(true);
            order.SetUnitCommand(request);
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2139dd0
void Homeland::PlotBuilderResourceGrab() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || !unit->GetBuildCharges() || !unit->GetPlot())
            continue;
        const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
        const int SEARCH_DISTANCE = 10;
        int bestDistance = SEARCH_DISTANCE + 1;
        GameCore::PlotCoord bestPlot;
        GameCore::PlotCoord homePlot;
        const GameCore::PlayerTypes owner = m_pPlayer->GetID();
        const GameCore::PlotCoord & unitLocation = unit->GetLocation();
        const auto search = [owner, this, map, unitLocation,
                             &bestDistance, &bestPlot, &homePlot](
                                const GameCore::Map::Plot::Instance * plot) {
            if (plot->GetOwner() != owner ||
                plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) return;
            if (plot->GetResourceType() == static_cast<GameCore::ResourceTypes>(-1)) return;
            const GameCore::ResourceTypes resource = plot->GetResourceType();
            if (!GameCore::Definition::Utility::IsResourceLuxury(resource) &&
                !GameCore::Definition::Utility::IsResourceStrategic(resource)) return;

            GameCore::City::Instance * city = m_pPlayer->GetCities().Find(
                plot->GetCityAttributes().GetOwningCity().GetID());
            if (city && city->GetOwner() == owner) {
                const int ringDistance = map->GetPlotDistance(
                    city->GetPlot()->GetLocation(), plot->GetLocation());
                const int unitDistance = map->GetPlotDistance(
                    plot->GetLocation(), unitLocation);
                if (ringDistance >= 4 && unitDistance < bestDistance) {
                    bestDistance = unitDistance;
                    bestPlot = plot->GetLocation();
                }
            }
            if (plot->GetOwner() == owner) homePlot = plot->GetLocation();
        };
        map->IterateNeighbors(unit->GetPlot(), SEARCH_DISTANCE, search);

        if (bestPlot.IsValid()) {
            order.SetID(*it);
            order.SetMarkComplete(true);
            if (unit->GetLocation() != bestPlot) {
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(bestPlot.x, bestPlot.y, 8));
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s, Move %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: Build Improvement",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                        bestPlot.x, bestPlot.y);
                }
            } else {
                GameCore::Unit::Operations::Request request;
                const GameCore::ImprovementTypes improvement =
                    GameCore::Unit::Operations::BuildImprovement::GetBestValidImprovement(
                        map->GetPlot(bestPlot), unit, owner);
                if (improvement != static_cast<GameCore::ImprovementTypes>(-1)) {
                    GameCore::Unit::Operations::BuildImprovement::MakeRequest(improvement, &request);
                    order.SetUnitOrder(request);
                    if (log && log->IsEnabled()) {
                        log->Message("%d, %d, %s, , , %s, Improvement %s",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                            m_pPlayer->GetID(), "HL: Build Improvement",
                            GameCore::Definitions::GetUnitDefinitions().At(
                                static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                            GameCore::Definitions::GetImprovementDefinitions().At(
                                static_cast<unsigned int>(improvement))->GetImprovementType());
                    }
                }
            }
            m_currentMoves.push_back(order);
        } else if (homePlot.IsValid() && unit->GetPlot()->GetOwner() != owner) {
            order.SetID(*it);
            order.SetMarkComplete(true);
            GameCore::Interfaces::ILogFile1 * fallbackLog =
                GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
            // XP2 checks homePlot but uses bestPlot for this unqueued request and its log.
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(bestPlot.x, bestPlot.y, 0));
            if (fallbackLog && fallbackLog->IsEnabled()) {
                fallbackLog->Message("%d, %d, %s, , , %s, Move %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Build Improvement",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    bestPlot.x, bestPlot.y);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2135c60
void Homeland::PlotExplorerMoves(bool hasBeenReleased) {
    GameCore::Game::Instance *const game = GameCore::Context::Globals::GetGame();
    GameCore::Map::Instance *const map = &game->GetMap();
    const GameCore::Player::Units & unitList = m_pPlayer->GetUnits();
    const GameCore::AI::InfluenceMap & influenceMap = m_pPlayer->GetInfluenceMap();
    HomelandUnit order;
    unsigned int moveFlags = 0x40u;
    if (!hasBeenReleased) moveFlags |= 0x2u;
    bool hasProcessedExploreMoves = false;
    bool hasExplorerMovesRemaining = true;
    int processingTimes = 0;
    const int MAX_EXPLORE_PROCESS = 3;
    (void)map;
    (void)influenceMap;

    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > startLocations;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    while (hasExplorerMovesRemaining && processingTimes < MAX_EXPLORE_PROCESS) {
        hasExplorerMovesRemaining = false;
        for (unsigned int & unitId : m_CurrentTurnUnits) {
            GameCore::Unit::Instance * unit = unitList.Find(unitId);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (hasProcessedExploreMoves &&
                GameCore::Formation::Movement::IsInZOC(unit->GetFormation())) continue;
            if (unit->GetMovesRemaining() == 0 ||
                unit->GetAIType() != static_cast<GameCore::UnitAITypes>(2) ||
                unit->GetDamage() > (unit->GetMaxDamage() >> 1)) continue;

            GameCore::PlotCoord exploreLocation = FindExplorationPoint(
                unit, moveFlags, *m_pPlayer, startLocations, processingTimes == 0, log);
            if (!exploreLocation.IsValid()) continue;
            startLocations.push_back(exploreLocation);
            order.SetID(unit->GetID());
            order.SetMarkComplete(false);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                exploreLocation.x, exploreLocation.y, static_cast<int>(moveFlags)));
            hasExplorerMovesRemaining = true;
            m_currentMoves.push_back(order);
        }
        ExecuteCurrentMoves();
        ++processingTimes;
        hasProcessedExploreMoves = true;
    }
}

// Linux XP2 RVA 0x2134880
void Homeland::Write(Serialization::OStream & stream) const {
    unsigned int version = 1;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_controlId;
    Serialization::EnumToStream(stream, m_additionalPriority.get());
    stream << m_prioritizedMoves;
}

// Linux XP2 RVA 0x21354d0
void Homeland::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(GameCore::INVALID_ID);
    if (m_controlId != GameCore::INVALID_ID) {
        m_pPlayer->GetAiControlManager().DestroyController(m_controlId.get());
        m_controlId = GameCore::INVALID_ID;
    }
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_pPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_pPlayer->GetSignals().OnDoTurnEnd.Unsubscribe(m_turnEndSignal);
    }
}

// Linux XP2 RVA 0x2135f40
void Homeland::PlotEndTurnMoves() {
    HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        order.SetID(*it);
        order.SetMarkComplete(true);
        {
            order.SetUnitOrder(GameCore::Unit::Operations::SkipTurn::MakeRequest());
        }
        m_currentMoves.push_back(order);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d)",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "HL: End Turn",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID());
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138f60
void Homeland::PlotMoveToSafety() {
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
    usedSafetyPoints.reserve(m_CurrentTurnUnits.size());
    for (auto it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        if (!unit->GetPlot()) continue;
        const int dangerLevel = m_pPlayer->GetInfluenceMap().GetInfluence(
            unit->GetPlot()->GetIndex());
        if (dangerLevel <= 0) continue;
        bool shouldFlee = true;
        if (unit->IsCombat() && !unit->IsEmbarked()) {
            if (unit->GetDamage() > 0) {
                if (!unit->IsBarbarian() ||
                    unit->GetDomain() != static_cast<GameCore::DomainTypes>(0)) {
                    shouldFlee = unit->GetDamage() * 4 >= unit->GetMaxDamage();
                }
            } else {
                if (unit->IsBarbarian()) {
                    shouldFlee = false;
                } else {
                    int acceptableDanger;
                    if (unit->GetBombardCombat() > 0) {
                        if (unit->GetCombat(false) > unit->GetBombardCombat() -
                                GameCore::Context::Globals::GetParameters()->
                                    COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER()) {
                            acceptableDanger = unit->GetCombat(false);
                        } else {
                            acceptableDanger = unit->GetBombardCombat() -
                                GameCore::Context::Globals::GetParameters()->
                                    COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER();
                        }
                    } else {
                        if (unit->GetCombat(false) > unit->GetRangedCombat()) {
                            acceptableDanger = unit->GetCombat(false);
                        } else {
                            acceptableDanger = unit->GetRangedCombat();
                        }
                    }
                    shouldFlee = dangerLevel > acceptableDanger + 15;
                }
            }
        }
        if (shouldFlee) MoveToSafestPoint(unit, usedSafetyPoints);
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x213a3a0
void Homeland::ExecuteCurrentMoves() {
    for (auto it = m_currentMoves.begin(); it != m_currentMoves.end(); ++it) {
        const HomelandUnit & move = *it;
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(move.GetID());
        if (!unit) continue;

        if (move.GetUnitOrder().eOperation !=
            static_cast<GameCore::UnitOperationTypes>(-1)) {
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, move.GetUnitOrder(), GameCore::Unit::Operations::USE_REQUEST);
            if (move.MarkComplete()) {
                unit->SetProcessedTurn(true);
                auto unitIt = std::find(
                    m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), move.GetID());
                if (unitIt != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(unitIt);
            }
        }

        if (move.GetUnitCommand().eCommand !=
            static_cast<GameCore::UnitCommandTypes>(-1) &&
            GameCore::Unit::Commands::Manager::Edit().CanStart(
                unit, move.GetUnitCommand(), false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, move.GetUnitCommand());
            if (move.MarkComplete()) {
                unit->SetProcessedTurn(true);
                auto unitIt = std::find(
                    m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), move.GetID());
                if (unitIt != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(unitIt);
            }
        }
    }
    m_currentMoves.clear();
}

// Linux XP2 RVA 0x213be90
void Homeland::MoveToSafestPoint(
    GameCore::Unit::Instance * unit,
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & usedSafetyPoints) {
    const GameCore::Map::Plot::Instance * const bestPlot = m_pPlayer->GetInfluenceMap().GetSafestMovePlotFor(
        unit, unit->GetFormation()->GetMovesRemaining(), &usedSafetyPoints, false, GameCore::PlotCoord(), 0);
    if (bestPlot) {
        usedSafetyPoints.push_back(bestPlot->GetLocation());
        HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetMarkComplete(true);
        order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
            bestPlot->GetX(), bestPlot->GetY(), 0));
        m_currentMoves.push_back(order);

        GameCore::Interfaces::ILogFile1 * log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "HL: Move To Safety",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID(), bestPlot->GetLocation().x, bestPlot->GetLocation().y);
        }
        return;
    }
    if (unit->IsBarbarian()) {
        HomelandUnit order;
        order.SetID(unit->GetID());
        order.SetMarkComplete(true);
        order.SetUnitOrder(GameCore::Unit::Operations::Fortify::MakeRequest());
        m_currentMoves.push_back(order);

        GameCore::Interfaces::ILogFile1 * log =
            GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Fortify in place",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "HL: Move To Safety",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x213a5d0
GameCore::PlotCoord Homeland::FindExplorationPoint(
    const GameCore::Unit::Instance * unit, unsigned int moveFlags,
    const GameCore::Player::Instance & unitOwner,
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & forbiddenLocations,
    bool isFirstExploreMove, GameCore::Interfaces::ILogFile1 * log) {
    GameCore::Context::Globals::GetMap();
    const GameCore::AI::InfluenceMap & influenceMap = unitOwner.GetInfluenceMap();
    const GameCore::PlotCoord moveCoordinate;
    if (!unit) return moveCoordinate;

    GameCore::AI::Planning::PlotsOnly movablePlots;
    movablePlots.Initialize(unit, false, 1);
    GameCore::Formation::Movement::BreadthFirstSearch(
        unit->GetFormation(), movablePlots, false, 1, moveFlags);
    int maxUnrevealedTiles = 0;
    int maxUnseenTiles = 0;
    GameCore::PlotCoord bestLocation;
    GameCore::PlotCoord bestFallbackLocation;
    bool hasGoodyHut = false;
    bool bestSpotHasRoad = false;
    for (const GameCore::PlotCoord & location : movablePlots) {
        const GameCore::Map::Plot::Instance * evalPlot =
            GameCore::Context::Globals::GetMap()->GetPlot(location);
        if (!evalPlot) continue;
        if (influenceMap.GetInfluence(evalPlot->GetIndex()) > 0) continue;
        if (std::find(forbiddenLocations.begin(), forbiddenLocations.end(), location) !=
            forbiddenLocations.end()) continue;
        if (!IsValidExplorerEndTurnPlot(unit, evalPlot)) continue;

        bool hasRoad = false;
        const int numUnrevealedTiles = ExpectedNumRevealedTiles(
            evalPlot, unitOwner.GetID(), unit->GetSightRange(), hasGoodyHut, hasRoad);
        const int numUnseenTiles = ExpectedNumUnseenTiles(
            evalPlot, unitOwner.GetID(), unit->GetSightRange());
        if (hasGoodyHut && unitOwner.IsMajor()) {
            bestLocation = location;
            break;
        }
        if (!bestSpotHasRoad && hasRoad && numUnrevealedTiles > 0) {
            bestLocation = location;
            maxUnrevealedTiles = numUnrevealedTiles;
            bestSpotHasRoad = hasRoad;
        } else if (numUnrevealedTiles > maxUnrevealedTiles) {
            maxUnrevealedTiles = numUnrevealedTiles;
            bestLocation = location;
        }
        if (numUnseenTiles > maxUnseenTiles || !bestFallbackLocation.IsValid()) {
            maxUnseenTiles = numUnseenTiles;
            bestFallbackLocation = location;
        }
    }

    forbiddenLocations.push_back(unit->GetLocation());
    if (bestLocation.IsValid()) {
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                unitOwner.GetID(), "HL: Explore",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID(), bestLocation.x, bestLocation.y);
        }
        return bestLocation;
    } else if (isFirstExploreMove && unit->GetLocation().IsValid()) {
        const GameCore::AI::Targets & targets = unitOwner.GetTargets();
        const GameCore::Map::Region::Instance * curRegion = unit->GetPlot()->GetRegion();
        const unsigned int curRegionId = curRegion
            ? curRegion->GetID() : static_cast<unsigned int>(-1);
        const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & primaryRegions =
            unitOwner.GetGrandStrategicAI().GetPrimaryRegions();
        const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & secondaryRegions =
            unitOwner.GetGrandStrategicAI().GetSecondaryRegions();
        const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & tertiaryRegions =
            unitOwner.GetGrandStrategicAI().GetTertiaryRegions();
        const GameCore::Formation::Instance * unitFormation = unit->GetFormation();

        if (curRegion) {
            if (targets.GetRegionPercentRevealed(curRegion->GetID()) < 1.0f) {
                GameCore::IdList curRegionList(1, curRegionId);
                const GameCore::Map::Plot::Instance * closestPlot =
                    GetClosestUnrevealedPlotInRegions(unit->GetLocation(), curRegionList, unit);
                if (closestPlot &&
                    std::find(forbiddenLocations.begin(), forbiddenLocations.end(),
                              closestPlot->GetLocation()) == forbiddenLocations.end() &&
                    GameCore::Formation::Movement::TestMoveTo(unitFormation, closestPlot->GetLocation(), 0)) {
                    if (log && log->IsEnabled()) {
                        log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                            unitOwner.GetID(), "HL: Explore cur region",
                            GameCore::Definitions::GetUnitDefinitions().At(
                                static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                            unit->GetID(), closestPlot->GetLocation().x, closestPlot->GetLocation().y);
                    }
                    return closestPlot->GetLocation();
                }
            }
        } else {
            // XP2 constructs the same one-element region list before the area search.
            GameCore::IdList curRegionList(1, curRegionId);
            const GameCore::Map::Plot::Instance * closestPlot =
                GetClosestUnrevealedPlotInArea(
                    unit->GetLocation(), unit->GetPlot()->GetArea()->GetID(), unit);
            if (closestPlot &&
                std::find(forbiddenLocations.begin(), forbiddenLocations.end(),
                          closestPlot->GetLocation()) == forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, closestPlot->GetLocation(), 0)) {
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        unitOwner.GetID(), "HL: Explore cur area",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), closestPlot->GetLocation().x, closestPlot->GetLocation().y);
                }
                return closestPlot->GetLocation();
            }
        }

        if (primaryRegions.size() != 0) {
            const GameCore::Map::Plot::Instance * closestPlot =
                GetClosestUnrevealedPlotInRegions(unit->GetLocation(), primaryRegions, unit);
            if (closestPlot &&
                std::find(forbiddenLocations.begin(), forbiddenLocations.end(),
                          closestPlot->GetLocation()) == forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, closestPlot->GetLocation(), 0)) {
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        unitOwner.GetID(), "HL: Explore primary regions",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), closestPlot->GetLocation().x, closestPlot->GetLocation().y);
                }
                return closestPlot->GetLocation();
            }
        }
        if (secondaryRegions.size() != 0) {
            const GameCore::Map::Plot::Instance * closestPlot =
                GetClosestUnrevealedPlotInRegions(unit->GetLocation(), secondaryRegions, unit);
            if (closestPlot &&
                std::find(forbiddenLocations.begin(), forbiddenLocations.end(),
                          closestPlot->GetLocation()) == forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, closestPlot->GetLocation(), 0)) {
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        unitOwner.GetID(), "HL: Explore secondary regions",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), closestPlot->GetLocation().x, closestPlot->GetLocation().y);
                }
                return closestPlot->GetLocation();
            }
        }
        if (tertiaryRegions.size() != 0) {
            const GameCore::Map::Plot::Instance * closestPlot =
                GetClosestUnrevealedPlotInRegions(unit->GetLocation(), tertiaryRegions, unit);
            if (closestPlot &&
                std::find(forbiddenLocations.begin(), forbiddenLocations.end(),
                          closestPlot->GetLocation()) == forbiddenLocations.end() &&
                GameCore::Formation::Movement::TestMoveTo(unitFormation, closestPlot->GetLocation(), 0)) {
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        unitOwner.GetID(), "HL: Explore tertiary regions",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                        unit->GetID(), closestPlot->GetLocation().x, closestPlot->GetLocation().y);
                }
                return closestPlot->GetLocation();
            }
        }

        if (bestFallbackLocation.IsValid()) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    unitOwner.GetID(), "HL: Explore fallback",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    unit->GetID(), bestFallbackLocation.x, bestFallbackLocation.y);
            }
            return bestFallbackLocation;
        }
    }
    return moveCoordinate;
}

// Linux XP2 RVA 0x213b490
bool Homeland::IsValidExplorerEndTurnPlot(
    const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    GameCore::Player::Instance *const player =
        &GameCore::Player::Manager::GetInstance().GetPlayer(unit->GetOwner());
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player->GetID());
    bool released = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() <
        player->GetTargets().GetReleaseTurn();
    const GameCore::Game::Climate::StormModel & storm =
        GameCore::Game::Climate::Manager::Get().GetStormModel();
    if (storm.GetActiveStormAtPlot(plot->GetIndex())) return false;
    if (unit->GetLocation() == plot->GetLocation()) return false;
    if (!visibility.IsRevealed(plot->GetLocation())) return false;
    if (plot->IsOwned() && plot->GetOwner() != player->GetID()) {
        if (player->IsAtWarWith(plot->GetOwner())) return released;
        if (!player->GetDiplomacy().HasOpenBordersFrom(plot->GetOwner()) &&
            !player->GetDiplomacy().HasAllied(plot->GetOwner())) return false;
    }
    if (plot->GetUnitCount() > 0) return false;
    GameCore::DomainTypes domain = unit->GetDomain();
    const GameCore::Map::Plot::Instance *unitPlot = unit->GetPlot();
    if (plot->GetArea() != unitPlot->GetArea() && !unit->CanEmbark()) {
        if (domain != static_cast<GameCore::DomainTypes>(0) || !plot->IsWater())
            return false;
    }
    if (plot->GetCityAttributes().GetDistrictType() !=
        static_cast<GameCore::DistrictTypes>(-1) &&
        plot->GetCityAttributes().GetOwningCity().GetOwner() != unit->GetOwner()) return false;
    return true;
}

// Linux XP2 RVA 0x213b6e0
int Homeland::ExpectedNumRevealedTiles(
    const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player,
    int baseVisibility, bool & hasGoodyHut, bool & hasRoad) {
    hasGoodyHut = false;
    hasRoad = false;
    int numUnrevealedNeighbors = 0;
    if (!plot) return numUnrevealedNeighbors;
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    if (plot->IsGoodyHut() && visibility.IsRevealed(plot->GetIndex())) {
        hasGoodyHut = true;
        return numUnrevealedNeighbors;
    }
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const int visRange = baseVisibility;
    const GameCore::PlotCoord origin = plot->GetLocation();
    static GameCore::Unit::Sight::PlotArray visiblePlots;
    visiblePlots.clear();
    visiblePlots.reserve(0x40);
    GameCore::Unit::Sight::Manager::GetSightPlots(
        player, visRange, origin.x, origin.y, false, false, visiblePlots);
    for (const GameCore::Unit::Sight::PlotEntry & visiblePlot : visiblePlots) {
        if (!visibility.IsRevealed(visiblePlot.m_uiIndex)) {
            ++numUnrevealedNeighbors;
        } else {
            if (!hasRoad && map->GetPlot(visiblePlot.m_uiIndex)->IsRoute()) hasRoad = true;
        }
    }
    return numUnrevealedNeighbors;
}

// Linux XP2 RVA 0x213b8a0
int Homeland::ExpectedNumUnseenTiles(
    const GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes player,
    int baseVisibility) {
    int numUnrevealedNeighbors = 0;
    if (!plot) return numUnrevealedNeighbors;
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const int visRange = baseVisibility;
    const GameCore::PlotCoord origin = plot->GetLocation();
    static GameCore::Unit::Sight::PlotArray visiblePlots;
    visiblePlots.clear();
    visiblePlots.reserve(0x40);
    GameCore::Unit::Sight::Manager::GetSightPlots(
        player, visRange, origin.x, origin.y, false, false, visiblePlots);
    for (const GameCore::Unit::Sight::PlotEntry & visiblePlot : visiblePlots) {
        if (!visibility.IsVisible(visiblePlot.m_uiIndex)) ++numUnrevealedNeighbors;
    }
    return numUnrevealedNeighbors;
}

// Linux XP2 RVA 0x213b9f0
const GameCore::Map::Plot::Instance * Homeland::GetClosestUnrevealedPlotInRegions(
    const GameCore::PlotCoord & origin, const GameCore::IdList & regionIds,
    const GameCore::Unit::Instance * unit) {
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(
            static_cast<GameCore::PlayerTypes>(unit->GetOwner()));
    const GameCore::Map::Plot::Instance * bestPlot = nullptr;
    int bestDistance = 0;
    int numPlots = map->GetPlotCount();
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance *const plot = map->GetPlotUnchecked(i);
        unsigned int plotRegion = plot->GetRegion()
            ? plot->GetRegion()->GetID() : static_cast<unsigned int>(-1);
        if (std::find(regionIds.begin(), regionIds.end(), plotRegion) == regionIds.end())
            continue;
        if (!visibility.IsRevealed(static_cast<unsigned int>(i)) &&
            (!bestPlot || map->GetPlotDistance(origin, plot->GetLocation()) < bestDistance) &&
            plot->GetUnitCount() == 0 &&
            GameCore::Unit::Placement::IsValidLocation(
                unit, plot->GetLocation(), 0, nullptr, 0x7fffffff, {})) {
            if (plot->GetUnitCount() != 0) continue;
            bestDistance = map->GetPlotDistance(origin, plot->GetLocation());
            bestPlot = plot;
        }
    }
    return bestPlot;
}

// Linux XP2 RVA 0x213bc10
const GameCore::Map::Plot::Instance * Homeland::GetClosestUnrevealedPlotInArea(
    const GameCore::PlotCoord & origin, GameCore::IDType areaId,
    const GameCore::Unit::Instance * unit) {
    const GameCore::Map::Instance *const map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(
            static_cast<GameCore::PlayerTypes>(unit->GetOwner()));
    const GameCore::Map::Plot::Instance * bestPlot = nullptr;
    int bestDistance = 0;
    int numPlots = map->GetPlotCount();
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance *const plot = map->GetPlotUnchecked(i);
        if (!plot) continue;
        unsigned int plotArea = plot->GetArea()
            ? static_cast<unsigned int>(plot->GetArea()->GetID())
            : static_cast<unsigned int>(-1);
        if (plotArea != areaId) continue;
        if (!visibility.IsRevealed(static_cast<unsigned int>(i)) &&
            (!bestPlot || map->GetPlotDistance(origin, plot->GetLocation()) < bestDistance) &&
            plot->GetUnitCount() == 0 &&
            GameCore::Unit::Placement::IsValidLocation(
                unit, plot->GetLocation(), 0, nullptr, 0x7fffffff, {})) {
            bestDistance = map->GetPlotDistance(origin, plot->GetLocation());
            bestPlot = plot;
        }
    }
    return bestPlot;
}

// Linux XP2 RVA 0x21358a0
void Homeland::PlotUnescortedCivilianAttackMoves() {
    const int TURNS_TO_ATTACK = 2;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_CIVILIAN) continue;
        const GameCore::Unit::Instance * enemyCivilian =
            GameCore::Unit::CManager::GetUnit(it->TargetId);
        if (!enemyCivilian || enemyCivilian->IsDelayedDeath()) continue;
        for (unsigned int & unitId : m_CurrentTurnUnits) {
            // Linux XP2 RVA 0x213c590
            GameCore::AI::HomelandUnit * const usedUnit = std::find_if(
                m_currentMoves.begin(), m_currentMoves.end(),
                [unitId](const GameCore::AI::HomelandUnit & planned) {
                    return planned.GetID() == unitId;
                });
            if (usedUnit != m_currentMoves.end()) continue;
            const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->IsHuman()) continue;
            if (!unit->GetFormation()->CanCapture()) continue;
            if (!unit->GetAiPlanner()) break;
            if (!unit->GetAiPlanner()->CanReach(
                    enemyCivilian->GetLocation(), TURNS_TO_ATTACK, false, 0, nullptr)) break;

            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(true);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                enemyCivilian->GetLocation().x, enemyCivilian->GetLocation().y, 0x10));
            m_currentMoves.push_back(order);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , %s (%d), %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Capture Civilian",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(enemyCivilian->GetType()))->GetUnitType(),
                    enemyCivilian->GetID(),
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    unit->GetID());
            }
            break;
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2136af0
void Homeland::PlotGreatPersonMoves() {
    (void)GameCore::Definitions::GetUnitDefinitions();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman() ||
            !curUnit->IsGreatPerson()) continue;

        GameCore::Unit::Commands::Request request =
            GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest();
        GameCore::Unit::Operations::Request religionRequest =
            GameCore::Unit::Operations::FoundReligion::MakeRequest();
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(
                curUnit, request, false, nullptr)) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Use Great Person",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                    curUnit->GetID());
            }
            GameCore::Unit::Commands::Manager::Edit().Start(curUnit, request);
        } else if (GameCore::Unit::Operations::Manager::Get().CanStart(
                       curUnit, religionRequest, nullptr, false, nullptr)) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d)",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Found Religion",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                    curUnit->GetID());
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                curUnit, religionRequest, GameCore::Unit::Operations::USE_REQUEST);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2136de0
void Homeland::PlotGoodyHutMoves() {
    const int TURNS_TO_ATTACK = 2;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_GOODY_HUT) continue;
        GameCore::IDType bestUnit = static_cast<GameCore::IDType>(-1);
        int closestDistance = 0;
        bool foundUnit = false;
        for (unsigned int unitId : m_CurrentTurnUnits) {
            GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() ||
                !(unit->GetMovesRemaining() > GameCore::FixedPoint{0})) continue;
            if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(
                    it->Location, TURNS_TO_ATTACK, false, 0, nullptr)) {
                GameCore::AI::HomelandUnit order;
                order.SetID(unitId);
                order.SetMarkComplete(false);
                GameCore::Unit::Operations::Request moveRequest =
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                        it->Location.x, it->Location.y, 0);
                order.SetUnitOrder(moveRequest);
                m_currentMoves.push_back(order);
                foundUnit = true;
            } else {
                const int distance = map->GetPlotDistance(unit->GetLocation(), it->Location);
                if (bestUnit == static_cast<GameCore::IDType>(-1) || distance < closestDistance) {
                    closestDistance = distance;
                    bestUnit = unitId;
                }
            }
        }
        if (!foundUnit && bestUnit != static_cast<GameCore::IDType>(-1)) {
            GameCore::AI::HomelandUnit order;
            order.SetID(bestUnit);
            order.SetMarkComplete(true);
            GameCore::Unit::Operations::Request moveRequest =
                GameCore::Unit::Operations::MoveTo::MakeRequest(
                    it->Location.x, it->Location.y, 0);
            order.SetUnitOrder(moveRequest);
            m_currentMoves.push_back(order);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21391d0
void Homeland::PlotFoundNationalPark() {
    GameCore::AI::HomelandUnit order;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & units =
        GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman() ||
            curUnit->GetDefinition()->GetParkCharges() <= 0) continue;
        const int bestSpot = m_pPlayer->GetCultureAI().GetBestParkSpot();
        if (bestSpot < 0) continue;
        const GameCore::Map::Plot::Instance * parkPlot = map->GetPlot(bestSpot);
        if (parkPlot->IsImpassable()) {
            const GameCore::Map::Plot::Instance * neighborPlot =
                map->GetAdjacentPlot(parkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(0));
            if (neighborPlot && !neighborPlot->IsImpassable()) {
                parkPlot = neighborPlot;
            } else {
                neighborPlot = map->GetAdjacentPlot(
                    parkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(5));
                if (neighborPlot && !neighborPlot->IsImpassable()) parkPlot = neighborPlot;
            }
        }
        const GameCore::PlotCoord bestLocation = parkPlot->GetLocation();
        const GameCore::AI::Planning::Instance * const unitPlanner =
            curUnit->GetAiPlanner();
        const bool canFoundParkThisTurn = unitPlanner &&
            unitPlanner->CanReach(bestLocation, 1, true, 0, nullptr);
        order.SetID(unitId);
        order.SetMarkComplete(!canFoundParkThisTurn);
        GameCore::Unit::Operations::Request moveRequest =
            GameCore::Unit::Operations::MoveTo::MakeRequest(
                bestLocation.x, bestLocation.y, 0);
        order.SetUnitOrder(moveRequest);
        m_currentMoves.push_back(order);
        if (canFoundParkThisTurn) {
            order.SetID(unitId);
            order.SetMarkComplete(true);
            {
                GameCore::Unit::Operations::Request designateRequest =
                    GameCore::Unit::Operations::DesignatePark::MakeRequest(
                        bestLocation.x, bestLocation.y);
                order.SetUnitOrder(designateRequest);
                m_currentMoves.push_back(order);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2137110
void Homeland::PlotMissionaryMoves() {
    GameCore::AI::HomelandUnit order;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * curUnit = m_pPlayer->GetUnits().Find(unitId);
        if (!curUnit || curUnit->IsDelayedDeath() || curUnit->IsHuman() ||
            (curUnit->GetReligion().GetSpreadCharges() <= 0 && curUnit->GetActionCharges() <= 0))
            continue;
        if (curUnit->GetDefinition()->IsEvangelizeBelief()) {
            GameCore::Unit::Operations::Request evangelize(
                GameCore::Unit::Operations::EvangelizeBelief::GetOperationType());
            if (GameCore::Unit::Operations::Manager::Get().CanStart(
                    curUnit, evangelize, nullptr, false, nullptr)) {
                order.SetID(unitId);
                order.SetMarkComplete(true);
                order.SetUnitOrder(evangelize);
                m_currentMoves.push_back(order);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d)",
                        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                        m_pPlayer->GetID(), "HL: Evangelize Belief",
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                        curUnit->GetID());
                }
                continue;
            }
        }

        GameCore::PlotCoord goalLocation = m_pPlayer->GetReligiousAI().GetBestCityForMissionary(curUnit);
        if (goalLocation.IsValid()) {
            order.SetID(unitId);
            order.SetMarkComplete(true);
            if (map->GetPlotDistance(curUnit->GetLocation(), goalLocation) <= 1) {
                order.SetUnitOrder(GameCore::Unit::Operations::SpreadReligion::MakeRequest());
            } else {
                GameCore::PlotCoord ringLocation;
                if (curUnit->GetAiPlanner() && curUnit->GetAiPlanner()->CanReach(
                        goalLocation, 2, false, 1, &ringLocation)) {
                    goalLocation = ringLocation;
                } else {
                    if (GameCore::Unit::Placement::IsValidLocation(
                            curUnit, goalLocation, 0x10, &ringLocation, 2, {}))
                        goalLocation = ringLocation;
                }
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    goalLocation.x, goalLocation.y, 0x1008));
                if (curUnit->GetAiPlanner() && curUnit->GetAiPlanner()->CanReach(
                        goalLocation, 1, true, 0, nullptr)) {
                    m_currentMoves.push_back(order);
                    if (curUnit->GetReligion().GetSpreadCharges() > 0) {
                        if (curUnit->GetReligion().GetEvictPercent() > 0 &&
                            map->GetPlot(goalLocation)->GetOwner() == m_pPlayer->GetID()) {
                            order.SetUnitOrder(
                                GameCore::Unit::Operations::RemoveHeresy::MakeRequest());
                        } else {
                            order.SetUnitOrder(
                                GameCore::Unit::Operations::SpreadReligion::MakeRequest());
                        }
                    } else if (curUnit->GetActionCharges() > 0) {
                        GameCore::Unit::Commands::Request dissentRequest;
                        GameCore::Unit::Commands::SpreadDissent::MakeRequests(
                            goalLocation, &dissentRequest);
                        order.SetUnitCommand(dissentRequest);
                    }
                }
            }
            m_currentMoves.push_back(order);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move: %d %d -> %d %d Dist: %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Move Missionary",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(curUnit->GetType()))->GetUnitType(),
                    curUnit->GetID(), curUnit->GetX(), curUnit->GetY(), goalLocation.x, goalLocation.y,
                    map->GetPlotDistance(curUnit->GetX(), curUnit->GetY(), goalLocation.x, goalLocation.y));
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138010
void Homeland::PlotReligiousCombatMoves() {
    GameCore::AI::HomelandUnit order;
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const GameCore::ReligionTypes favoredReligion =
        m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favoredReligion == static_cast<GameCore::ReligionTypes>(-1)) return;
    for (auto it = m_pPlayer->GetTargets().begin(); it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_RELIGIOUS_UNIT) continue;
        const GameCore::Unit::Instance * const & religiousUnit =
            GameCore::Unit::CManager::GetUnit(it->TargetId);
        if (!religiousUnit ||
            favoredReligion == religiousUnit->GetReligion().GetReligionType()) continue;
        ::Types::Vector<const GameCore::Unit::Instance *,
                        ::Types::LinearAlloc::Default<1, 0> > availableUnits;
        for (unsigned int & unitId : m_CurrentTurnUnits) {
            const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || unit->IsHuman() ||
                unit->GetReligion().GetReligiousStrength() <= 0 ||
                unit->GetCombatModifiers().IsCannotAttack()) continue;
            if (!unit->GetAiPlanner()) continue;
            if (unit->GetAiPlanner()->CanReach(
                    religiousUnit->GetLocation(), 2, true, 1, nullptr))
                availableUnits.push_back(unit);
        }
        ::Types::Vector<GameCore::AI::CombatOrders,
                        ::Types::LinearAlloc::Default<1, 0> > orders;
        // Linux XP2 RVA 0x213c1f0
        m_pPlayer->GetTacticalAI().PlanCombatMoves(
            availableUnits, m_pPlayer->GetTargets().GetTargetList().Filter(
                // Linux XP2 RVA 0x213c570
                [](const GameCore::AI::AiTarget & target) {
                    return target.TargetType == TARGET_RELIGIOUS_UNIT;
                }), orders, true, true);
        if (log && log->IsEnabled()) {
            for (GameCore::AI::CombatOrders & combatOrder : orders) {
                if (combatOrder.MoveIndex < 0) continue;
                const GameCore::Unit::Instance * attacker =
                    m_pPlayer->GetUnits().Find(combatOrder.SourceUnit.GetID());
                log->Message(
                    "%d, %d, %s, %s, %s (%d), %s (%d), Expected Damage: %d, Move %d %d Attack %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "Religious Combat",
                    GameCore::AI::Targets::TargetName(TARGET_RELIGIOUS_UNIT),
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(religiousUnit->GetType()))->GetUnitType(),
                    religiousUnit->GetID(),
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(attacker->GetType()))->GetUnitType(),
                    attacker->GetID(), combatOrder.ExpectedDamage,
                    combatOrder.MovePosition.x, combatOrder.MovePosition.y,
                    combatOrder.AttackPosition.x, combatOrder.AttackPosition.y);
            }
        }
        m_pPlayer->GetTacticalAI().ExecuteAttack(orders);
        ::Types::Vector<GameCore::PlotCoord,
                        ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
        usedSafetyPoints.reserve(availableUnits.size());
        for (const GameCore::Unit::Instance * const & unit : availableUnits) {
            if (unit->HasMoved() || unit->HasAttacked()) continue;
            GameCore::Unit::Instance * mutableUnit =
                m_pPlayer->GetUnits().Find(unit->GetID());
            MoveToSafestPoint(mutableUnit, usedSafetyPoints);
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21385c0
void Homeland::PlotReligiousHealMoves() {
    const GameCore::ReligionTypes favoredReligion =
        m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favoredReligion == static_cast<GameCore::ReligionTypes>(-1)) return;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && !unit->IsHuman() &&
            unit->GetReligion().GetReligiousHealCharges() > 0) {
            const GameCore::Unit::Instance * nearestWoundedUnit = nullptr;
            int nearestWoundedUnitDist = 0;
            const GameCore::Unit::Instance * nearestReligiousUnit = nullptr;
            int nearestReligiousUnitDist = 0;
            for (const GameCore::Unit::Instance & myUnit : m_pPlayer->GetUnits()) {
                if (myUnit.GetID() == unit->GetID()) continue;
                if (myUnit.IsDelayedDeath() || myUnit.GetReligion().GetReligiousStrength() <= 0) continue;
                const int distance = map->GetPlotDistance(unit->GetLocation(), myUnit.GetLocation());
                if (myUnit.GetDamage() > 0 &&
                    (!nearestWoundedUnit || distance < nearestWoundedUnitDist)) {
                    nearestWoundedUnit = &myUnit;
                    nearestWoundedUnitDist = distance;
                } else if (myUnit.GetDamage() == 0 &&
                           (!nearestReligiousUnit || distance < nearestReligiousUnitDist)) {
                    nearestReligiousUnit = &myUnit;
                    nearestReligiousUnitDist = distance;
                }
            }
            GameCore::PlotCoord goal;
            if (nearestWoundedUnit && unit->GetAiPlanner()->CanReach(
                    nearestWoundedUnit->GetLocation(), 1, true, 1, &goal)) {
                GameCore::AI::HomelandUnit order;
                order.SetID(unit->GetID());
                order.SetMarkComplete(true);
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    goal.x, goal.y, 0));
                m_currentMoves.push_back(order);
                order.SetUnitOrder(GameCore::Unit::Operations::ReligiousHeal::MakeRequest());
                m_currentMoves.push_back(order);
            } else if (nearestReligiousUnit &&
                       nearestReligiousUnitDist < nearestWoundedUnitDist * 2) {
                GameCore::AI::HomelandUnit order;
                order.SetID(unit->GetID());
                order.SetMarkComplete(true);
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    nearestReligiousUnit->GetLocation().x,
                    nearestReligiousUnit->GetLocation().y, 0x1000));
                m_currentMoves.push_back(order);
            } else if (nearestWoundedUnit) {
                GameCore::AI::HomelandUnit order;
                order.SetID(unit->GetID());
                order.SetMarkComplete(true);
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    nearestWoundedUnit->GetLocation().x,
                    nearestWoundedUnit->GetLocation().y, 0x1000));
                m_currentMoves.push_back(order);
            } else {
                GameCore::AI::HomelandUnit order;
                order.SetID(unit->GetID());
                order.SetMarkComplete(true);
                order.SetUnitOrder(GameCore::Unit::Operations::Fortify::MakeRequest());
                m_currentMoves.push_back(order);
            }
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2138af0
void Homeland::PlotRockbandMoves() {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath() || unit->IsHuman() ||
            !GameCore::Rules::Tourism::CanEverTourismBomb(unit)) continue;
        if (unit->GetExperience().GetVeteranName() ==
            String::Base<String::UTF8>::EmptyString) {
            GameCore::LocalizationString unitName;
            GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
                GameCore::Context::Globals::GetGame(),
                &GameCore::Game::Instance::GetRandNum);
            if (GameCore::Game::NameManager::Edit().GenerateUnitName(
                    *unit, unitName, random)) {
                unit->EditExperience().SetVeteranName(unitName.c_str());
            }
        }
        const ::Types::Vector<GameCore::AI::RockBandAnalysis,
                              ::Types::LinearAlloc::Default<1, 0> > & destinations =
            m_pPlayer->GetCultureAI().GetRockBandDestinations();
        GameCore::PlotCoord destination;
        for (const GameCore::AI::RockBandAnalysis & dest : destinations) {
            if (dest.BestUnit() == unit->GetID()) destination = dest.Location();
        }
        if (destination.IsValid()) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetMarkComplete(false);
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                destination.x, destination.y, 0x1000));
            m_currentMoves.push_back(order);
            GameCore::AI::HomelandUnit command;
            command.SetID(unit->GetID());
            command.SetMarkComplete(true);
            command.SetUnitOrder(GameCore::Unit::Operations::XP2::TourismBomb::MakeRequest(destination));
            m_currentMoves.push_back(command);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move: %d %d -> %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "HL: Rock Band Move",
                    GameCore::Definitions::GetUnitDefinitions().At(
                        static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                    unit->GetID(), unit->GetLocation().x, unit->GetLocation().y,
                    destination.x, destination.y);
            }
            (void)map;
        }
    }
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x21394e0
void Homeland::PlotWanderMoves() {
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    GameCore::Player::Units & unitList = m_pPlayer->EditUnits();
    const GameCore::AI::InfluenceMap & influenceMap = m_pPlayer->GetInfluenceMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    (void)GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    GameCore::AI::HomelandUnit order;
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        GameCore::Unit::Instance * unit = unitList.Find(unitId);
        if (unit && !unit->HasProcessedTurn() && !unit->IsDelayedDeath()) {
            GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1> targetList;
            const GameCore::AI::Planning::Instance * planning = unit->GetAiPlanner();
            if (!planning) continue;
            const unsigned int uiLayerID = unit->GetLocationLayer();
            for (const GameCore::AI::Planning::Instance::MoveInformation & goal : *planning) {
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                        goal.ReachablePosition, uiLayerID);
                if (GameCore::Unit::Placement::HasVisibleEnemyUnit(
                        m_pPlayer->GetID(), plotUnits) ||
                    GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        unit->GetFormation(), plotUnits, false)) continue;
                if (goal.NumTurns != 1) continue;
                int weight;
                if (influenceMap.GetInfluence(goal.ReachablePosition))
                    weight = plotUnits.size() ? 4 : 1;
                else
                    weight = 2;
                if (!visibility.IsRevealed(goal.ReachablePosition) || plotUnits.size())
                    weight *= 2;
                targetList.push_back(goal.ReachablePosition, weight);
            }
            if (targetList.size() > 0) {
                const GameCore::PlotCoord kTarget =
                    targetList.ChooseAtRandom(&fcn, "Random Direction");
                order.SetID(unit->GetID());
                order.SetMarkComplete(false);
                order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                    kTarget.x, kTarget.y, 0));
                m_currentMoves.push_back(order);
            }
        }
    }
    (void)map;
    ExecuteCurrentMoves();
}

// Linux XP2 RVA 0x2139860
void Homeland::PlotSupportFormationMoves() {
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (unsigned int & unitId : m_CurrentTurnUnits) {
        const GameCore::Unit::Instance * unit = m_pPlayer->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetFormationClass() != static_cast<GameCore::FormationClassTypes>(2) &&
            !unit->GetDefinition()->IsFoundCity()) continue;
        if (unit->GetFormation()->GetUnits().size() != 1) continue;
        const GameCore::AI::Planning::Instance * const & aiPlanner = unit->GetAiPlanner();
        if (!aiPlanner) continue;
        const GameCore::Unit::Instance * bestUnit = nullptr;
        const GameCore::Map::Plot::Instance * bestPlot = nullptr;
        int bestCombatValue = 0;
        int bestDistance = 0;
        for (const GameCore::Unit::Instance & combatUnit : m_pPlayer->GetUnits()) {
            if (combatUnit.IsDelayedDeath() || !combatUnit.GetLocation().IsValid()) continue;
            if (combatUnit.GetAiController() != GameCore::INVALID_ID &&
                combatUnit.GetAiController() != m_controlId.get()) continue;
            if (combatUnit.GetDomain() != unit->GetDomain() ||
                combatUnit.GetCombat(false) <= 0) continue;
            if (combatUnit.GetFormation()->IncludesUnitOfClass(unit->GetFormationClass())) continue;
            if (aiPlanner->CanReach(combatUnit.GetLocation(), 2, false, 0, nullptr)) {
                if (bestUnit && combatUnit.GetCombat(false) <= bestCombatValue) continue;
                bestCombatValue = combatUnit.GetCombat(false);
                bestUnit = &combatUnit;
                bestPlot = combatUnit.GetPlot();
            } else {
                if (bestCombatValue != 0 && bestUnit) continue;
                const int distance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                    combatUnit.GetLocation(), unit->GetLocation());
                if (distance < bestDistance || !bestUnit) {
                    bestDistance = distance;
                    bestUnit = &combatUnit;
                    bestPlot = combatUnit.GetPlot();
                }
            }
        }
        if (bestUnit) {
            GameCore::AI::HomelandUnit order;
            order.SetID(unit->GetID());
            order.SetUnitOrder(GameCore::Unit::Operations::MoveTo::MakeRequest(
                bestPlot->GetX(), bestPlot->GetY(), 0));
            m_currentMoves.push_back(order);
            GameCore::AI::HomelandUnit formOrder;
            GameCore::Unit::Commands::Request formCommand;
            GameCore::Unit::Commands::EnterFormation::MakeRequests(
                unit->GetComponentID(), &formCommand);
            formOrder.SetID(unit->GetID());
            formOrder.SetUnitCommand(formCommand);
            // XP2 passes the move order (r12) to both pushes at 0x2139be8 and 0x2139c49.
            m_currentMoves.push_back(order);
        }
        if (log && log->IsEnabled() && bestUnit) {
            log->Message("%d, %d, %s, , , %s (%d), %d %d",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(),
                m_pPlayer->GetID(), "Support Formation",
                GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<unsigned int>(unit->GetType()))->GetUnitType(),
                unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
        }
    }
    ExecuteCurrentMoves();
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Homeland::~Homeland() {}
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2134860
OStream& operator<<(OStream& stream, const GameCore::AI::Homeland& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21348f0
IStream& operator>>(IStream& stream, GameCore::AI::Homeland& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2134bd0
HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai)
    : m_parent(ai) {}

// Linux XP2 RVA 0x21351c0
void Homeland::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_HOMELAND}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21354c0
bool GameCore::AI::Homeland::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21355a0
void Homeland::EstablishPriorities() { m_prioritizedMoves.edit().Update(); }

} // namespace GameCore::AI
