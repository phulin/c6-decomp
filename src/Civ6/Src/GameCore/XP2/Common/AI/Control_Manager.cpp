#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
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
#include "Reconstruction/auto/Serialization/Functions.inl"
#include <algorithm>

// (conversion instantiation removed)
template void ::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>::Destroy(unsigned*, unsigned);

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201d2b0
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("AI::Control::Manager"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_hasOutOfTurnProcessing(AutoVariableString("m_hasOutOfTurnProcessing"), m_syncArchive, false, false),
      m_bInitialized(AutoVariableString("m_bInitialized"), m_syncArchive, false, false),
      m_bSyncTurns(AutoVariableString("m_bSyncTurns"), m_syncArchive, false, false),
      m_bRunningAsHuman(AutoVariableString("m_bRunningAsHuman"), m_syncArchive, false, false),
      m_currentPriority(AutoVariableString("m_currentPriority"), m_syncArchive,
                        ControlPriority::CP_INVALID_PRIORITY, false),
      m_destroying(AutoVariableString("m_destroying"), m_syncArchive, GameCore::INVALID_ID, false) {}

// Linux XP2 RVA 0x201d690
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x201d9a0
void Manager::Initialize(GameCore::Player::Instance * player) {
    m_controllers.Clear();
    const GameCore::Configuration::Game::Instance & kConfiguration =
        *GameCore::Context::Globals::GetConfiguration();
    m_bSyncTurns = kConfiguration.IsNetworkMultiplayer();
    m_player = player;
    m_bInitialized = true;
    m_hasOutOfTurnProcessing = false;
    m_bRunningAsHuman = false;
    m_currentPriority = ControlPriority::CP_INVALID_PRIORITY;
    m_destroying = GameCore::INVALID_ID;
    InitArchive();

    m_unitCreatedHandle = player->GetSignals().OnUnitCreated.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnUnitCreated));
    m_connectionSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnPlayerConnectionChange));
    m_disconnectionSignal = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnPlayerConnectionChange));
}

// Linux XP2 RVA 0x201dde0
void Manager::InitializePostLoad() {
    if (!m_player) return;

    m_activationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetCityManager(), &GameCore::AI::CityManager::DoTurnActivate));
    if (m_player->IsBarbarian()) {
        m_activationFunctions.push_back(GameCore::Message::Slot(
            GameCore::Barbarian::Manager::Edit(), &GameCore::Barbarian::Manager::DoTurnActivate));
    } else if (m_player->IsFreeCities()) {
        m_activationFunctions.push_back(GameCore::Message::Slot(
            GameCore::FreeCities::Manager::Edit(), &GameCore::FreeCities::Manager::DoTurnActivate));
    }
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->EditUnitPlanning(), &GameCore::AI::Planning::Manager::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetDiplomaticAI(), &GameCore::AI::Diplomatic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetReligiousAI(), &GameCore::AI::Religious::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->EditTargets(), &GameCore::AI::Targets::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetGrandStrategicAI(), &GameCore::AI::GrandStrategic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        GameCore::AI::Governors::Edit(m_player), &GameCore::AI::Governors::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetResearchAI(), &GameCore::AI::Research::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetEconomicAI(), &GameCore::AI::Economic::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetEspionageAI(), &GameCore::AI::Espionage::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetCultureAI(), &GameCore::AI::CultureAi::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetMilitaryAI(), &GameCore::AI::Military::DoTurnActivate));
    m_activationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurnActivate));

    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->EditTargets(), &GameCore::AI::Targets::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetCityManager(), &GameCore::AI::CityManager::DoTurn));
    m_turnFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetReligiousAI(), &GameCore::AI::Religious::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurn));
    m_turnFunctions.push_back(
        GameCore::Message::Slot(m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurn));

    m_deactivationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetHomelandAI(), &GameCore::AI::Homeland::DoTurnEnd));
    m_deactivationFunctions.push_back(
        GameCore::Message::Slot(m_player->GetTacticalAI(), &GameCore::AI::Tactical::DoTurnEnd));
    m_deactivationFunctions.push_back(GameCore::Message::Slot(
        m_player->GetBehaviorTreeManager(), &GameCore::AI::BehaviorTree::Manager::DoTurnEnd));

    for (GameCore::AI::Control::Contract *& contract : m_managedContracts) {
        if (contract) contract->InitializePostLoad();
    }
}

// Linux XP2 RVA 0x201dbd0
void Manager::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_CONTROL_MANAGER}.GetBits()
        : UINT32_MAX);
    m_activationFunctions.clear();
    m_turnFunctions.clear();
    m_deactivationFunctions.clear();
}

// Linux XP2 RVA 0x201f0e0
void Manager::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    if (contract) m_managedContracts.push_back(contract);
}

// Linux XP2 RVA 0x201e5e0
GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

// Linux XP2 RVA 0x201e620
const GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) const {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

// Linux XP2 RVA 0x201f2c0
void Manager::GetMyUnits(GameCore::IDType id, GameCore::IdList & unitList) const {
    unitList.clear();
    const GameCore::Player::Units & kPlayerUnits = m_player->GetUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == id && !it->IsDelayedDeath()) {
            unitList.push_back(it->GetID());
        }
    }
}

// Linux XP2 RVA 0x201f3a0
void Manager::GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const {
    cityList.clear();
    const GameCore::Player::Cities & kPlayerCities = m_player->GetCities();
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        if (it->GetAiController() == id) {
            cityList.push_back(it->GetID());
        }
    }
}

// Linux XP2 RVA 0x201f020
bool Manager::IsDoneTurn() const {
    return m_currentPriority == ControlPriority::CP_INVALID_PRIORITY;
}

// Linux XP2 RVA 0x201f930
void Manager::AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const {
    auto * city = GameCore::City::CManager::EditCity(
        GameCore::Player::ComponentID{m_player->GetID(), cityId, GameCore::Player::ComponentID::CITY});
    if (city) city->SetAiController(controlId);
}

// Linux XP2 RVA 0x201f250
bool Manager::CheckContract(GameCore::IDType id) const {
    for (Contract * contract : m_managedContracts) {
        if (contract && contract->GetId() == id) return true;
    }
    return false;
}

// Linux XP2 RVA 0x201f1e0
GameCore::AI::Control::Contract * Manager::FindContract(GameCore::IDType id) {
    GameCore::AI::Control::Contract * result = nullptr;
    auto it = m_managedContracts.begin();
    auto end = m_managedContracts.end();
    for (; it != end; ++it) {
        if (*it && (*it)->GetId() == id) {
            result = *it;
            break;
        }
    }
    return result;
}

// Linux XP2 RVA 0x201f040
void Manager::SubmitContract(GameCore::AI::Control::Handle & contract) {
    if (contract != nullptr &&
        contract->GetProgress() <= Contract::ContractProgress::CP_CLAIMED) {
        contract->SubmitContract();
        m_managedContracts.push_back(contract.get());
        if (m_player->GetSignals().OnReceivedNewContract.Dispatch(contract)) {
            contract->MarkContractAccepted();
        }
    }
}

// Linux XP2 RVA 0x201dc60
void Manager::OnUnitCreated(GameCore::Unit::Instance * unit) {
    if (m_player->IsTurnActive() && !m_player->IsHuman()) {
        for (auto controller = m_controllers.Begin(); controller != m_controllers.End(); ++controller) {
            if (controller->GetRecruitPriority() == ControlPriority::CP_DEFAULT_PRIORITY) {
                unit->SetProcessedTurn(true);
                unit->FinishMoves();
                break;
            }
        }

        if (m_currentPriority == ControlPriority::CP_INVALID_PRIORITY) {
            m_currentPriority = ControlPriority::CP_DEFAULT_PRIORITY;
        }
    }
}

// Linux XP2 RVA 0x201dd70
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    if (m_player->GetID() == player && m_player->IsHuman()) {
        for (Contract *& contract : m_managedContracts) {
            contract->CancelContract();
        }
    }
}

// Linux XP2 RVA 0x201f470
void Manager::RecruitUnits(GameCore::AI::Control::ControlPriority priority,
                           GameCore::IDType id,
                           GameCore::AI::Control::UnitEvaluator * evaluator,
                           int value,
                           bool overrideLocks) const {
    if (!evaluator) return;

    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > availableUnits;
    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == GameCore::INVALID_ID && !it->HasProcessedTurn() &&
            !it->IsDelayedDeath()) {
            availableUnits.push_back(&*it);
        }
    }

    GameCore::Unit::Commands::Request exitFormation;
    GameCore::Unit::Commands::ExitFormation::MakeRequests(&exitFormation);
    if (evaluator->ChooseUnitsFrom(availableUnits)) {
        for (GameCore::Unit::Instance * unit : availableUnits) {
            unit->SetAiController(id);
            if (unit->GetFormation()->GetUnitCount() > 1) {
                for (unsigned int unitId : unit->GetFormation()->GetUnits()) {
                    if (unitId != unit->GetID()) {
                        auto* formationUnit = kPlayerUnits.Find(unitId);
                        if (formationUnit && formationUnit->GetAiController() != GameCore::INVALID_ID &&
                            GameCore::Unit::Commands::Manager::Edit().CanStart(unit, exitFormation, false, nullptr)) {
                            GameCore::Unit::Commands::Manager::Edit().Start(unit, exitFormation);
                        }
                    }
                }
            }
        }
    }

    if (evaluator->IsDoneRecruiting()) return;

    GameCore::IdList controllerUnits;
    controllerUnits.clear();
    availableUnits.clear();
    controllerUnits = m_player->GetSignals().OnRequestUnits.Dispatch(
        priority, value, overrideLocks, id);
    ASL::StdLib::Sort::sort(controllerUnits.begin(), controllerUnits.end());

    for (auto unitIt = controllerUnits.begin(); unitIt != controllerUnits.end(); ++unitIt) {
        GameCore::Unit::Instance * unit = m_player->GetUnits().Find(*unitIt);
        if (unit && !unit->HasProcessedTurn() && !unit->IsDelayedDeath()) {
            availableUnits.push_back(unit);
        }
    }

    if (availableUnits.size() != 0 && evaluator->ChooseUnitsFrom(availableUnits)) {
        for (GameCore::Unit::Instance * it : availableUnits) {
            it->SetAiController(id);
            if (it->GetFormation()->GetUnitCount() > 1 &&
                GameCore::Unit::Commands::Manager::Edit().CanStart(it, exitFormation, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(it, exitFormation);
            }
        }
    }
}

// Linux XP2 RVA 0x201e480
void Manager::DestroyController(GameCore::IDType controlId) {
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}

// Linux XP2 RVA 0x201e410
GameCore::AI::Control::Instance * Manager::CreateController(GameCore::AI::Control::Callbacks * functionoid) {
    if (m_bInitialized.get()) {
        GameCore::AI::Control::Instance * controller;
        GameCore::IDType controlId = m_controllers.Add(&controller);
        if (!controller->Initialize(controlId, functionoid)) {
            m_controllers.Remove(controlId);
            controller = nullptr;
        }
        return controller;
    }
    return nullptr;
}

// Linux XP2 RVA 0x201e4d0
void Manager::FreeUnits(GameCore::IDType controlId) {
    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() == controlId) it->SetAiController(GameCore::INVALID_ID);
    }
}

// Linux XP2 RVA 0x201e660
void Manager::BeginTurn() {
    Context::Globals::GetGame()->GetGlobalAi().ProcessAi();
    m_hasOutOfTurnProcessing = false;
    m_hasOutOfTurnProcessing = m_player->GetSignals().OnStartNewTurn.Dispatch(
        ControlPriority::CP_INVALID_PRIORITY);

    for (auto it = m_controllers.Begin(); it != m_controllers.End(); ++it) {
        if (!it->IsValid()) it->MarkForDestroy();
    }

    for (auto it = m_controllers.Begin(); it != m_controllers.End();) {
        if (it->ShouldDestroy()) {
            m_destroying = it->GetID();
            FreeUnits(it->GetID());
            it = m_controllers.Remove(it);
            m_destroying = GameCore::INVALID_ID;
        } else {
            ++it;
        }
    }
    Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
}

// Linux XP2 RVA 0x201e880
void Manager::DoTurnActivate(bool isFirstActivation) {
    SetStartTurnTime();
    GameCore::Game::GetInstance().IncrementGameStateLock();
    m_bRunningAsHuman = m_player->IsHuman();
    if (!m_bRunningAsHuman.get() && !m_player->IsHuman()) {
        Context::Globals::GetGame()->GetGlobalAi().ProcessAi();
    }
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();

    auto continueProcessing = [] {
        return GameCore::AI::OffTurnProcessingStatus::PROCESSED_CONTINUE;
    };
    int processCount = 0;
    const int MAX_PROCESS_LOOPS = 25;
    while (m_player->GetSignals().OnOffTurnProcessing.Dispatch(continueProcessing) &&
           processCount++ < MAX_PROCESS_LOOPS) {
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    }
    Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();

    m_hasOutOfTurnProcessing = false;
    GameCore::Game::GetInstance().DecrementGameStateLock();

    GameCore::Player::Units & kPlayerUnits = m_player->EditUnits();
    for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
        if (it->GetAiController() != GameCore::INVALID_ID && !Find(it->GetAiController())) {
            it->SetAiController(GameCore::INVALID_ID);
        }
    }

    m_currentPriority = ControlPriority::CP_STRATEGIC_PRIORITY;
    while (static_cast<int>(m_currentPriority.get()) >= 0) {
        for (auto & activator : m_activationFunctions) {
            activator(m_currentPriority.get(), isFirstActivation);
        }
        m_currentPriority = static_cast<ControlPriority>(
            static_cast<int>(m_currentPriority.get()) - 1);
    }
    m_currentPriority = ControlPriority::CP_STRATEGIC_PRIORITY;

    Reporting::Event::Send(0xa235ddf7u, static_cast<int>(m_player->GetID()));
}

// Linux XP2 RVA 0x201eb70
void Manager::DoTurn() {
    if (m_player->IsTurnActive()) {
        if (m_bRunningAsHuman.get() && !m_player->IsHuman()) {
            DoTurnDeactivate(false);
            DoTurnActivate(false);
        }

        while (static_cast<int>(m_currentPriority.get()) >= 0) {
            bool priorityFinished = true;
            for (auto & turn : m_turnFunctions) {
                priorityFinished &= turn(m_currentPriority.get());
            }
            if (priorityFinished && static_cast<int>(m_currentPriority.get()) >= 0) {
                for (auto & deactivator : m_deactivationFunctions) {
                    deactivator(m_currentPriority.get());
                }
                m_currentPriority = static_cast<ControlPriority>(
                    static_cast<int>(m_currentPriority.get()) - 1);
            }

            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
            if (m_player->IsHuman() && m_currentPriority == ControlPriority::CP_INVALID_PRIORITY) {
                Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
            }
        }
    } else if (!m_bSyncTurns.get()) {
        m_hasOutOfTurnProcessing = m_player->GetSignals().OnOffTurnProcessing.Dispatch(
            std::function<GameCore::AI::OffTurnProcessingStatus()>([] {
                return GameCore::AI::OffTurnProcessingStatus::PROCESSED_STOP;
            }));
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
    }
}

// Linux XP2 RVA 0x201edb0
void Manager::DoTurnDeactivate(bool finishProcessingFirst) {
    if (finishProcessingFirst) {
        do {
            if (static_cast<int>(m_currentPriority.get()) < 0) break;
            bool priorityFinished = true;
            for (auto & turn : m_turnFunctions) {
                priorityFinished &= turn(m_currentPriority.get());
            }
            if (priorityFinished && static_cast<int>(m_currentPriority.get()) >= 0) {
                for (auto & deactivator : m_deactivationFunctions) {
                    deactivator(m_currentPriority.get());
                }
                m_currentPriority = static_cast<ControlPriority>(
                    static_cast<int>(m_currentPriority.get()) - 1);
            }
        } while (finishProcessingFirst);
    }

    m_player->GetSignals().OnDoTurnDeactivate.Dispatch(ControlPriority::CP_INVALID_PRIORITY);

    if (finishProcessingFirst) {
        for (auto it = m_controllers.Begin(); it != m_controllers.End();) {
            if (it->ShouldDestroy()) {
                m_destroying = it->GetID();
                FreeUnits(it->GetID());
                it = m_controllers.Remove(it);
                m_destroying = GameCore::INVALID_ID;
            } else {
                ++it;
            }
        }
    }

    if (!m_bRunningAsHuman.get() && !m_player->IsHuman()) {
        Context::Globals::GetGame()->GetGlobalAi().EndAiProcessing();
    }
    TurnComplete();
}

// Linux XP2 RVA 0x201f100
void Manager::RemoveContract(GameCore::IDType id) {
    m_managedContracts.erase(
        std::remove_if(m_managedContracts.begin(), m_managedContracts.end(),
            [id](const Contract * contract) {
                return contract && contract->GetId() == id;
            }));
}

// Linux XP2 RVA 0x201d810
void Manager::Uninitialize() {
    m_syncArchive.SetID(GameCore::INVALID_ID);
    while (m_controllers.Size()) {
        auto controller = m_controllers.Begin();
        m_controllers.Remove(controller->GetID());
    }
    if (m_player) {
        m_player->GetSignals().OnUnitCreated.Unsubscribe(m_unitCreatedHandle);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Unsubscribe(m_connectionSignal);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Unsubscribe(m_disconnectionSignal);
    }
    m_player = nullptr;
    m_hasOutOfTurnProcessing = false;
    m_bInitialized = false;
    m_currentPriority = ControlPriority::CP_INVALID_PRIORITY;
    m_destroying = GameCore::INVALID_ID;
    // Destroying a contract removes it from this vector, so restart after each delete.
retryManagedContracts:
    if (m_managedContracts.size() > 0) {
        for (Contract *& contract : m_managedContracts) {
            if (contract) {
                delete contract;
                goto retryManagedContracts;
            }
        }
        m_managedContracts.size();
    }
    m_managedContracts.clear();
}

// Linux XP2 RVA 0x201cf80
void Manager::Write(Serialization::OStream & stream) const {
    unsigned int version = 2;
    stream << version;
    stream << m_player->GetID();
    stream << m_currentPriority;
    stream << m_controllers;
    stream << m_hasOutOfTurnProcessing;
    stream << m_bRunningAsHuman;
    stream << m_managedContracts.size();
    for (Contract * const & contract : m_managedContracts) {
        if (!contract) {
            stream << int(-1);
        } else {
            Serialization::EnumToStream(stream, contract->m_contractType);
            stream << *contract;
        }
    }
}

// Linux XP2 RVA 0x201d0c0
void Manager::Read(Serialization::IStream & stream) {
    unsigned int version;
    stream >> version;
    int owner;
    stream >> owner;
    m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    Initialize(m_player);
    InitArchive();
    stream >> m_currentPriority;
    stream >> m_controllers;
    stream >> m_hasOutOfTurnProcessing;
    Serialization::ReadVersioned(stream, m_bRunningAsHuman.edit(), version, 2, false);
    int numContracts;
    stream >> numContracts;
    m_managedContracts.reserve(numContracts);
    for (int i = 0; i < numContracts; ++i) {
        GameCore::AI::Control::ContractType contractType;
        Serialization::EnumFromStream(stream, contractType);
        if (contractType != static_cast<GameCore::AI::Control::ContractType>(-1)) {
            Contract * contract = GameCore::Context::Globals::GetGame()->GetGlobalAi()
                .GetControlFactory().CreateRawContract(contractType);
            stream >> *contract;
            m_managedContracts.push_back(contract);
        }
    }
    const GameCore::Configuration::Game::Instance & kConfiguration =
        *GameCore::Context::Globals::GetConfiguration();
    m_bSyncTurns = kConfiguration.IsNetworkMultiplayer();
    m_bInitialized = true;
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

template Signals::CollectorFirstValid<PlotCoord>::CollectorFirstValid();
template Signals::CollectorVector<::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>>::CollectorVector();

// Linux XP2 RVA 0x2026f80
Signals::CollectorOne::CollectorOne()
    : m_result(false) {}

// Linux XP2 RVA 0x2026f90
auto Signals::CollectorOne::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027000
bool Signals::CollectorOne::operator()(AI::OffTurnProcessingStatus res) {
    m_result |= res != AI::OffTurnProcessingStatus::NOT_PROCESSED;
    return res != AI::OffTurnProcessingStatus::PROCESSED_STOP;
}

} // namespace GameCore::Player

template GameCore::Message::CollectorOr<bool>::CollectorOr();

// Linux XP2 RVA 0x213d5d0
bool GameCore::AI::Control::UnitEvaluator::IsDoneRecruiting() const {
    return false;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x201cf60
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201d0a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Manager& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x201d260
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Handle & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201f2b0
GameCore::PlayerTypes Manager::GetPlayer() const {
    return m_player->GetID();
}

} // namespace GameCore::AI::Control
