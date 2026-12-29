// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/inc/c6ops.hpp"
#include "Reconstruction/inc/c6prog.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandAiRecruiter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Context_Achievements.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "EASTL/string.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Reconstruction/src/GameCore/Interfaces/IAchievements1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4910
void Manager::InitializePostLoad() {
    for (auto& tree : m_behaviorTrees) tree.InitializePostLoad();
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e4bf0
GameCore::AI::BehaviorTree::BehaviorTree * Manager::CreateOneUseBehaviorTree(const ::String::Basic & treeName, const ::String::Basic & ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4d90
bool Manager::DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id{destroyArchive.GetID()};
    auto& manager = Context::Globals::GetPlayer(id.GetPlayer()).GetBehaviorTreeManager();
    // The archive callback looks up the physical slot, unlike FindById.
    if (!manager.m_behaviorTrees.Find(id.GetID())) return false;
    manager.m_behaviorTrees.Remove(id.GetID());
    return true;
}

// Linux XP2 RVA 0x26e5350
void Manager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTriggeredTreesHandler();
    handler.ExecuteAgendaQuery(m_triggeredTrees, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x26e4860
void Manager::InitializeArchive() {
    const Player::ComponentID id{m_player->GetID(), 0, Player::ComponentID::AI_BEHAVIORTREE_MANAGER};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(3);

    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        0xfb86ecbfu,
        L"AI_Behavior_Trees.csv",
        0,
        "Game Turn, Player, System, Tree, Node, Result, Data");
    GameCore::Interfaces::ILoggingManager1* logging =
        GameCore::Context::Globals::GetLogging();
    logging->SetTypeEnabled(
        0xfb86ecbfu,
        GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x26e5300
void Manager::OnPlayerConnectionChange(GameCore::PlayerTypes player) {
    if (player == m_player->GetID() && m_player->IsHuman()) m_behaviorTrees.Destroy();
}

// Linux XP2 RVA 0x26e4c50
void Manager::RemoveTree(GameCore::IDType id) {
    if (auto* tree = FindById(id)) tree->MarkForDestroy();
}

// Linux XP2 RVA 0x26e4c70
GameCore::AI::BehaviorTree::BehaviorTree* Manager::FindById(GameCore::IDType id) {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// Linux XP2 RVA 0x26e4cb0
const GameCore::AI::BehaviorTree::BehaviorTree* Manager::FindById(GameCore::IDType id) const {
    auto* tree = m_behaviorTrees.Find(id);
    return tree && tree->GetTreeId() == id ? tree : nullptr;
}

// Linux XP2 RVA 0x26e4c10
void Manager::DestroyTree(GameCore::IDType id, GameCore::IDType operationId) {
    m_behaviorTrees.Remove(id);
    if (operationId != UINT32_MAX)
        m_player->GetMilitaryAI().EndOperation(operationId);
}

// Linux XP2 RVA 0x26e4cf0
FAutoArchive* Manager::CreateBehaviorTree(FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    const GameCore::Player::ComponentID behaviorTreeId{archiveHeader.GetID()};
    auto& player = Context::Globals::GetPlayer(behaviorTreeId.GetPlayer());
    auto& treeManager = player.GetBehaviorTreeManager();
    auto* tree = treeManager.m_behaviorTrees.AddAt(behaviorTreeId.GetID());
    if (tree) {
        tree->GetAutoArchive().load(archiveData);
        tree->m_treeManager = &treeManager;
        tree->SyncDefsToBlackboard();
        return &tree->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x26e4e00
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation) {
        for (auto& tree : m_behaviorTrees)
            tree.Reset(priority, firstActivation);
    }
}

// Linux XP2 RVA 0x26e53a0
void Manager::DoTurnEnd(GameCore::AI::Control::ControlPriority priority) {
    for (auto& tree : m_behaviorTrees)
        tree.DoGameCoreActions(priority);

    bool hasDestroyedTree = true;
    while (hasDestroyedTree) {
        hasDestroyedTree = false;
        for (auto& tree : m_behaviorTrees)
            hasDestroyedTree |= tree.CheckForDestroy(priority);
    }
}

// Linux XP2 RVA 0x26e4ae0
GameCore::AI::BehaviorTree::BehaviorTree* Manager::CreateBehaviorTree(
    const ::String::Basic& treeName,
    const ::String::Basic& ownerName,
    GameCore::AI::BehaviorTree::BehaviorTree* parentTree,
    const char* parentTag) {
    if (parentTree) return nullptr;
    GameCore::AI::BehaviorTree::BehaviorTree* newTree = nullptr;
    if (!m_player->IsHuman()) {
        GameCore::IDType treeId = m_behaviorTrees.Add(&newTree);
        if (newTree) {
            ::String::Basic dataTag;
            dataTag.Format("%d", treeId);
            GameCore::AI::BehaviorTree::Factory::Get().CopyBehaviorTree(
                *newTree, treeName, ownerName, *this);
            if (!newTree->IsInitialized()) {
                m_behaviorTrees.Remove(treeId);
                newTree = nullptr;
            }
            if (newTree) newTree->InitializeTreeId(treeId);
        }
    }
    return newTree;

}

// Linux XP2 RVA 0x26e4ea0
bool Manager::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    bool finished = true;
    for (auto& tree : m_behaviorTrees)
        finished &= tree.Update(priority);

    bool hasDestroyedTree = true;
    while (hasDestroyedTree) {
        hasDestroyedTree = false;
        for (auto& tree : m_behaviorTrees)
            hasDestroyedTree |= tree.CheckForDestroy(priority);
    }
    return finished;
}

// Linux XP2 RVA 0x26e49b0
void Manager::Reset() {
    m_blackboard.edit().Clear();
    m_behaviorTrees.Destroy();
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    if (m_player) {
        m_player->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnAiUnitEvent.Unsubscribe(m_aiEventSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Unsubscribe(m_connectionSignal);
        Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Unsubscribe(m_disconnectionSignal);
    }
    m_triggeredTrees.clear();
}

// Linux XP2 RVA 0x26e4fc0
void Manager::OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis* trigger) {
    if (aiEvent == GameCore::AI::AiEvent::NO_AI_EVENT) return;
    if (static_cast<int>(aiEvent) >= static_cast<int>(m_triggeredTrees.size())) return;

    const auto& eventRef =
        GameCore::Definitions::GetAiEventDefinitions().At(static_cast<int>(aiEvent));
    if (m_triggeredTrees[static_cast<int>(aiEvent)].OpName.IsEmpty()) {
        if (m_triggeredTrees[static_cast<int>(aiEvent)].TreeName.IsEmpty()) return;

        GameCore::AI::BehaviorTree::BehaviorTree* tree;
        {
            ::String::Basic ownerName(eventRef->GetEventType());
            tree = CreateOneUseBehaviorTree((
                m_triggeredTrees[static_cast<int>(aiEvent)].TreeName.c_str()), ownerName);
        }
        if (!tree) return;
        tree->AddToAiControl(
            *m_player,
            static_cast<GameCore::AI::Control::ControlPriority>(m_triggeredTrees[static_cast<int>(aiEvent)].Priority));
        if (!trigger) return;

        const unsigned int controlId = tree->GetControlId();
        for (unsigned int& unitId : trigger->UnitList) {
            GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
            if (!unit) continue;
            unit->SetAiController(controlId);
            GameCore::PlotCoord goal;
            unit->SetAiGoal(goal);
        }
        tree->AssignTrigger(*trigger);
        return;
    }

    GameCore::PlotCoord target;
    if (trigger && trigger->UnitList.size()) {
        GameCore::Unit::Instance* unit =
            m_player->GetUnits().Find(trigger->UnitList[0]);
        if (unit) target = unit->GetLocation();
    }

    GameCore::AI::Operation::Operation* operation =
        m_player->GetMilitaryAI().StartMilitaryOperation(
            GameCore::Utilities::MakeHash(
                m_triggeredTrees[static_cast<int>(aiEvent)].OpName.c_str()),
            target,
            true);
    if (operation) {
        if (trigger) {
            for (unsigned int& unitId : trigger->UnitList) {
                GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
                if (unit) operation->AssignToTeam(unit, 0);
            }
            GameCore::AI::BehaviorTree::BehaviorTree* tree =
                m_behaviorTrees.Find(operation->GetTreeManagerId());
            if (tree) tree->AssignTrigger(*trigger);
        }
        if (!operation->GetTargetPoint().IsValid()) operation->ForceTargetSwitch();
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e4060
void Manager::Write(Serialization::OStream& stream) const {
    stream << 1u;
    stream << m_player->GetID();
    stream << m_blackboard;
    stream << m_behaviorTrees;
}

// Linux XP2 RVA 0x26e40e0
void Manager::Read(Serialization::IStream& stream) {
    uint version;
    int player;
    stream >> version;
    stream >> player;
    m_player = &Context::Globals::GetPlayer(static_cast<PlayerTypes>(player));
    stream >> m_blackboard;
    stream >> m_behaviorTrees;
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4150
Manager::Manager()
    : m_syncArchive(*this, "AI::BehaviorTree::Manager", AutoVariable::GetSyncManager()),
      m_blackboard("m_blackboard", m_syncArchive),
      m_player(nullptr) {}

// Linux XP2 RVA 0x26e4460
void Manager::Initialize(Player::Instance* player) {
    m_player = player;
    m_blackboard.edit().Initialize();
    InitializeLists();
    InitializeArchive();
}

// Linux XP2 RVA 0x26e4490
void Manager::InitializeLists() {
    if (GlobalAi::HasAiPersonality(m_player)) {
        auto* db = Context::Globals::GetContext()->GetGameplayDatabase();
        m_treeCountQuery.reset(db->Query(
            "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT ON "
            "BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
        m_treeNodesQuery.reset(db->Query(
            "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeId, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
            "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY "
            "BTN.NodeId", -1));
        m_treeNodeDataQuery.reset(db->Query(
            "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD INNER JOIN "
            "BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName INNER JOIN "
            "NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType INNER JOIN "
            "DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? AND "
            "TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));
        auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTriggeredTreesHandler();
        auto leader = GlobalAi::GetLeaderType(m_player);
        if (leader != LeaderTypes::NO_LEADER) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<uint>(leader))->GetLeaderType();
            handler.ExecuteLeaderQuery(m_triggeredTrees, name, m_player->GetCivilizationType(), m_player->GetHandicap());
        }
    }

    m_turnActivatedSignal = GetOwner()->GetSignals().OnTurnActivate.Subscribe(Message::Slot(this, &Manager::DoTurnActivate));
    m_turnSignal = GetOwner()->GetSignals().OnDoTurn.Subscribe(Message::Slot(this, &Manager::DoTurn));
    m_aiEventSignal = GetOwner()->GetSignals().OnAiUnitEvent.Subscribe(Message::Slot(this, &Manager::OnAiEvent));
    m_connectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        Message::Slot(this, &Manager::OnPlayerConnectionChange));
    m_disconnectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        Message::Slot(this, &Manager::OnPlayerConnectionChange));
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI::BehaviorTree {
Manager::~Manager() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x26e4040
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26e40c0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Manager& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization
