#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b3d50
const ::String::Basic & BehaviorTreeControlCallbacks::GetName() const {
    return m_parent->GetTreeName();
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include <algorithm>
#include <cstring>
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtAddGoalTech.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ArchaeologistNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BuildFromCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtBuildImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ClearPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtChooseCityForBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtConcurrentNode.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtRunBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NuclearNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtMoveUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NavalSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtPriorityNode.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtSequenceNode.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

#include "Reconstruction/src/GameCore/AI/BehaviorTree/NodeTypes.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace GameCore::AI::BehaviorTree {

bool BehaviorTree::s_UpdateFunctionsInitialized;
decltype(BehaviorTree::s_SelectorUpdateFunctions) BehaviorTree::s_SelectorUpdateFunctions;
decltype(BehaviorTree::s_DecoratorUpdateFunctions) BehaviorTree::s_DecoratorUpdateFunctions;
decltype(BehaviorTree::s_SelectorParentFunctions) BehaviorTree::s_SelectorParentFunctions;
decltype(BehaviorTree::s_LeafUpdateFunctions) BehaviorTree::s_LeafUpdateFunctions;
decltype(BehaviorTree::s_DecisionUpdateFunctions) BehaviorTree::s_DecisionUpdateFunctions;
decltype(BehaviorTree::s_ExecuteFunctions) BehaviorTree::s_ExecuteFunctions;
decltype(BehaviorTree::s_NextIndexFunctions) BehaviorTree::s_NextIndexFunctions;
decltype(BehaviorTree::s_LogFunctions) BehaviorTree::s_LogFunctions;

// Linux XP2 RVA 0x26b4600
void BehaviorTree::InitializeUpdateFunctions() {
    s_UpdateFunctionsInitialized = true;
    s_SelectorUpdateFunctions.Reset(nullptr);
    s_DecoratorUpdateFunctions.Reset(nullptr);
    s_SelectorParentFunctions.Reset(nullptr);
    s_LeafUpdateFunctions.Reset(nullptr);
    s_DecisionUpdateFunctions.Reset(nullptr);
    s_ExecuteFunctions.Reset(nullptr);
    s_NextIndexFunctions.Reset(nullptr);
    s_LogFunctions.Reset(nullptr);

    s_SelectorUpdateFunctions[NT_CONCURRENT] = &ConcurrentNode::Update;
    s_SelectorUpdateFunctions[NT_PRIORITY] = &PriorityNode::Update;
    s_SelectorUpdateFunctions[NT_SEQUENCE] = &SequenceNode::Update;

    s_DecoratorUpdateFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Update;
    s_DecoratorUpdateFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Update;
    s_DecoratorUpdateFunctions[NT_NOT] = &NotNode::Update;
    s_DecoratorUpdateFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Update;
    s_DecoratorUpdateFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::Update;
    s_DecoratorUpdateFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::Update;
    s_DecoratorUpdateFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Update;

    s_SelectorParentFunctions[NT_CONCURRENT] = &ConcurrentNode::ParentUpdate;
    s_SelectorParentFunctions[NT_PRIORITY] = &PriorityNode::ParentUpdate;
    s_SelectorParentFunctions[NT_SEQUENCE] = &SequenceNode::ParentUpdate;
    s_SelectorParentFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_NOT] = &NotNode::ParentUpdate;
    s_SelectorParentFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::ParentUpdate;
    s_SelectorParentFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::ParentUpdate;

    s_LeafUpdateFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Update;
    s_LeafUpdateFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Update;
    s_LeafUpdateFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Update;
    s_LeafUpdateFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Update;
    s_LeafUpdateFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Update;
    s_LeafUpdateFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Update;
    s_LeafUpdateFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Update;
    s_LeafUpdateFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Update;
    s_LeafUpdateFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Update;
    s_LeafUpdateFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Update;
    s_LeafUpdateFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Update;
    s_LeafUpdateFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Update;
    s_LeafUpdateFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Update;
    s_LeafUpdateFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Update;
    s_LeafUpdateFunctions[NT_MOVEUNIT] = &MoveUnitNode::Update;
    s_LeafUpdateFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Update;
    s_LeafUpdateFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Update;
    s_LeafUpdateFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Update;
    s_LeafUpdateFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Update;
    s_LeafUpdateFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Update;
    s_LeafUpdateFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Update;
    s_LeafUpdateFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Update;
    s_LeafUpdateFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Update;
    s_LeafUpdateFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Update;
    s_LeafUpdateFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Update;
    s_LeafUpdateFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Update;
    s_LeafUpdateFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Update;
    s_LeafUpdateFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Update;
    s_LeafUpdateFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Update;
    s_LeafUpdateFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Update;

    s_DecisionUpdateFunctions[NT_BARBARIAN_RAID] = &BarbarianRaidingScoreNode::Update;
    s_DecisionUpdateFunctions[NT_BARBARIAN_RECRUIT] = &BarbarianRecruitNode::Update;
    s_DecisionUpdateFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Update;
    s_DecisionUpdateFunctions[NT_CHECK_PLOT] = &CheckPlotNode::Update;
    s_DecisionUpdateFunctions[NT_CHOOSE_CITY] = &ChooseCityForBuildingNode::Update;
    s_DecisionUpdateFunctions[NT_CHOOSE_IMPROVEMENT] = &ChooseImprovementNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_THREATENED] = &IsCityThreatenedNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_CAN_ALPHA] = &CanAlphaStrikeCityNode::Update;
    s_DecisionUpdateFunctions[NT_CITY_BUILD_RAILROAD] = &ChooseRailroadTarget::Update;
    s_DecisionUpdateFunctions[NT_DECODE_TRIGGER] = &DecodeTriggerNode::Update;
    s_DecisionUpdateFunctions[NT_FIND_TARGETS] = &FindTargetsNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_VALID_TARGET] = &HasValidTargetNode::Update;
    s_DecisionUpdateFunctions[NT_FINDUNIT] = &FindAvailableUnitNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_GREAT_PERSON] = &HasGreatPersonNode::Update;
    s_DecisionUpdateFunctions[NT_HAS_INQUISITION] = &HasInquisitionNode::Update;
    s_DecisionUpdateFunctions[NT_IS_AT_WAR] = &IsAtWarNode::Update;
    s_DecisionUpdateFunctions[NT_IS_NEAR_FALLOUT] = &IsNearFalloutNode::Update;
    s_DecisionUpdateFunctions[NT_LOCK_UNITS] = &LockUnitsNode::Update;
    s_DecisionUpdateFunctions[NT_LUA_SCRIPT] = &LuaScriptNode::Update;
    s_DecisionUpdateFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Update;
    s_DecisionUpdateFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Update;
    s_DecisionUpdateFunctions[NT_RESERVE_PLOT] = &ReservePlotNode::Update;
    s_DecisionUpdateFunctions[NT_RUNTREE] = &RunBehaviorTreeNode::Update;
    s_DecisionUpdateFunctions[NT_SPY_CHOOSE_MISSION] = &SpyChooseMissionNode::Update;
    s_DecisionUpdateFunctions[NT_WILL_USE_NUKES] = &WillUseNukesNode::Update;

    s_ExecuteFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Execute;
    s_ExecuteFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Execute;
    s_ExecuteFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Execute;
    s_ExecuteFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Execute;
    s_ExecuteFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Execute;
    s_ExecuteFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Execute;
    s_ExecuteFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Execute;
    s_ExecuteFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Execute;
    s_ExecuteFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Execute;
    s_ExecuteFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Execute;
    s_ExecuteFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Execute;
    s_ExecuteFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Execute;
    s_ExecuteFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Execute;
    s_ExecuteFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Execute;
    s_ExecuteFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Execute;
    s_ExecuteFunctions[NT_MOVEUNIT] = &MoveUnitNode::Execute;
    s_ExecuteFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Execute;
    s_ExecuteFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Execute;
    s_ExecuteFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Execute;
    s_ExecuteFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Execute;
    s_ExecuteFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Execute;
    s_ExecuteFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Execute;
    s_ExecuteFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Execute;
    s_ExecuteFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Execute;
    s_ExecuteFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Execute;
    s_ExecuteFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Execute;
    s_ExecuteFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Execute;
    s_ExecuteFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Execute;
    s_ExecuteFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Execute;
    s_ExecuteFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Execute;
    s_ExecuteFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Execute;
    s_ExecuteFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Execute;

    for (uint i = 0; i < s_NextIndexFunctions.get().size(); ++i) {
        s_NextIndexFunctions[i] = &BehaviorTree::DefaultNextIndexFunction;
        s_LogFunctions[i] = &BehaviorTree::DefaultLogFunction;
    }

    s_NextIndexFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Next;
    s_NextIndexFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Next;
    s_NextIndexFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Next;
    s_NextIndexFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Next;
    s_NextIndexFunctions[NT_SEQUENCE] = &SequenceNode::Next;

    s_LogFunctions[NT_ADDGOALTECH] = &AddGoalTechNode::Log;
    s_LogFunctions[NT_ARCHAEOLOGIST_DIG] = &ArcheologistDigNode::Log;
    s_LogFunctions[NT_ARCHAEOLOGIST_DONATE] = &ArchaeologistDonateNode::Log;
    s_LogFunctions[NT_BARBARIAN_RAID] = &BarbarianRaidingScoreNode::Log;
    s_LogFunctions[NT_BARBARIAN_RECRUIT] = &BarbarianRecruitNode::Log;
    s_LogFunctions[NT_BARBARIAN_SPAWN] = &BarbarianSpawnRateNode::Log;
    s_LogFunctions[NT_BUILDIMPROVEMENT] = &BuildImprovementNode::Log;
    s_LogFunctions[NT_BUILDMILITARYIMPROVEMENT] = &BuildMilitaryImprovementNode::Log;
    s_LogFunctions[NT_BUILDPRODUCTION] = &BuildProductionNode::Log;
    s_LogFunctions[NT_BUILD_FROM_CITY] = &BuildFromCityNode::Log;
    s_LogFunctions[NT_CANCEL_CONTRACT] = &CancelContractNode::Log;
    s_LogFunctions[NT_CHECK_PLOT] = &CheckPlotNode::Log;
    s_LogFunctions[NT_CHOOSE_IMPROVEMENT] = &ChooseImprovementNode::Log;
    s_LogFunctions[NT_CITY_ATTACK_UNITS] = &CityAttackUnitsNode::Log;
    s_LogFunctions[NT_CITY_THREATENED] = &IsCityThreatenedNode::Log;
    s_LogFunctions[NT_CITY_CAN_ALPHA] = &CanAlphaStrikeCityNode::Log;
    s_LogFunctions[NT_CITY_BUILD_RAILROAD] = &ChooseRailroadTarget::Log;
    s_LogFunctions[NT_CLEAR_PLOT] = &ClearPlotNode::Log;
    s_LogFunctions[NT_DECODE_TRIGGER] = &DecodeTriggerNode::Log;
    s_LogFunctions[NT_DIPLOMACY] = &OperationDiplomacy::Log;
    s_LogFunctions[NT_FIND_TARGETS] = &FindTargetsNode::Log;
    s_LogFunctions[NT_HAS_VALID_TARGET] = &HasValidTargetNode::Log;
    s_LogFunctions[NT_FINDUNIT] = &FindAvailableUnitNode::Log;
    s_LogFunctions[NT_IS_AT_WAR] = &IsAtWarNode::Log;
    s_LogFunctions[NT_IS_NEAR_FALLOUT] = &IsNearFalloutNode::Log;
    s_LogFunctions[NT_LUA_SCRIPT] = &LuaScriptNode::Log;
    s_LogFunctions[NT_RECRUIT_UNITS] = &RecruitUnitsNode::Log;
    s_LogFunctions[NT_CHOOSE_CITY] = &ChooseCityForBuildingNode::Log;
    s_LogFunctions[NT_LOCK_UNITS] = &LockUnitsNode::Log;
    s_LogFunctions[NT_OPERATION_MILITARY_FORMATION] = &OperationMakeFormation::Log;
    s_LogFunctions[NT_USE_SCRIPTED_COMMAND] = &UseScriptedCommand::Log;
    s_LogFunctions[NT_NAVAL_CHOOSE_TARGET] = &NavalChooseTargetDecorator::Log;
    s_LogFunctions[NT_NAVAL_PATROL] = &NavalPatrolNode::Log;
    s_LogFunctions[NT_NAVAL_PILLAGE] = &NavalPillageNode::Log;
    s_LogFunctions[NT_NOTIFY_OWNER] = &NotifyOwnerNode::Log;
    s_LogFunctions[NT_OPERATION_MOVE] = &OperationMoveNode::Log;
    s_LogFunctions[NT_OPERATION_ATTACK] = &OperationAttackTarget::Log;
    s_LogFunctions[NT_OPERATION_CHANGE_TARGET] = &OperationChangeTarget::Log;
    s_LogFunctions[NT_OPERATION_AIR_ATTACK] = &OperationAirstrikeCityNode::Log;
    s_LogFunctions[NT_OPERATION_CITY_ATTACK] = &OperationAttackCityNode::Log;
    s_LogFunctions[NT_OPERATION_IS_READY] = &OperationIsReadyNode::Log;
    s_LogFunctions[NT_OPERATION_GARRISON_CITY] = &OperationGarrisonCityNode::Log;
    s_LogFunctions[NT_OPERATION_LAUNCH_NUKES] = &LaunchNukesNode::Log;
    s_LogFunctions[NT_OPERATION_NAVAL_ESCORT] = &OperationNavalEscort::Log;
    s_LogFunctions[NT_OPERATION_PILLAGE] = &OperationPillageCityNode::Log;
    s_LogFunctions[NT_OPERATION_PROTECT] = &OperationProtectUnits::Log;
    s_LogFunctions[NT_OPERATION_SIEGE_CITY] = &OperationSiegeCityNode::Log;
    s_LogFunctions[NT_OPERATION_MOVE_ATTACK] = &OperationAttackUnits::Log;
    s_LogFunctions[NT_HAS_GREAT_PERSON] = &HasGreatPersonNode::Log;
    s_LogFunctions[NT_HAS_INQUISITION] = &HasInquisitionNode::Log;
    s_LogFunctions[NT_LAUNCH_INQUISITION] = &LaunchInquisitionNode::Log;
    s_LogFunctions[NT_MAKE_FORMATION] = &MakeFormationNode::Log;
    s_LogFunctions[NT_MOVEUNIT] = &MoveUnitNode::Log;
    s_LogFunctions[NT_PROTECT_UNIT] = &ProtectUnitNode::Log;
    s_LogFunctions[NT_RESERVE_PLOT] = &ReservePlotNode::Log;
    s_LogFunctions[NT_RUNTREE] = &RunBehaviorTreeNode::Log;
    s_LogFunctions[NT_SETTLE_ACTION] = &SettleActionNode::Log;
    s_LogFunctions[NT_SPY_CHOOSE_MISSION] = &SpyChooseMissionNode::Log;
    s_LogFunctions[NT_SPY_DO_OPERATION] = &SpyDoOperationNode::Log;
    s_LogFunctions[NT_SPY_MOVE_TO_CITY] = &SpyMoveToCityNode::Log;
    s_LogFunctions[NT_DIFFICULTY_DECORATOR] = &DifficultyDecorator::Log;
    s_LogFunctions[NT_INTERVAL_DECORATOR] = &IntervalDecorator::Log;
    s_LogFunctions[NT_PLAYER_ABILITY_DECORATOR] = &HasPlayerAbilityDecorator::Log;
    s_LogFunctions[NT_TURNLIMIT_DECORATOR] = &TurnLimitDecorator::Log;
    s_LogFunctions[NT_CONTRACT_DECORATOR] = &ContractManagerDecorator::Log;
    s_LogFunctions[NT_PURCHASE_PLOT] = &PurchasePlotNode::Log;
    s_LogFunctions[NT_UPGRADE_UNITS] = &UpgradeUnitsNode::Log;
    s_LogFunctions[NT_USE_GREAT_PERSON] = &UseGreatPersonNode::Log;
    s_LogFunctions[NT_WILL_USE_NUKES] = &WillUseNukesNode::Log;
}

// Linux XP2 RVA 0x26b38d0
void BehaviorTree::Write(Serialization::OStream& stream) const {
    const unsigned int version = 5;
    stream << version;
    stream << m_numNodes;
    stream << m_treeManager->GetOwner()->GetID();
    stream << m_controlId;
    stream << m_isActive;
    stream << m_isTemporary;
    stream << m_markForDestroy;
    stream << m_allowRecruiting;
    stream << m_actionsTaken;
    stream << m_name;
    stream << m_ownerName;
    Serialization::EnumToStream(stream, m_requestPriority);
    Serialization::EnumToStream(stream, m_recruitPriority);
    stream << m_treeId;
    stream << m_operationId;
    stream << m_presentValue;
    stream << m_trigger;
    stream << m_actionStates;
    stream << m_decisionStates;
    stream << m_definitions;
    stream << m_managedContracts;
}

// Linux XP2 RVA 0x26b3a60
void BehaviorTree::Read(Serialization::IStream& stream) {
    Uninitialize();

    unsigned int version;
    stream >> version;
    unsigned int numNodes;
    stream >> numNodes;
    GameCore::PlayerTypes ownerType;
    Serialization::EnumFromStream(stream, ownerType);
    GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(ownerType);
    Initialize(numNodes, player.GetBehaviorTreeManager(), false);

    stream >> m_controlId;
    if (m_controlId != GameCore::INVALID_ID) {
        if (auto* controller = player.GetAiControlManager().Find(m_controlId.get()))
            controller->Initialize(m_controlId.get(), &m_callbacks);
    }

    stream >> m_isActive;
    stream >> m_isTemporary;
    stream >> m_markForDestroy;
    Serialization::ReadVersioned(stream, m_allowRecruiting, version, 2, true);
    Serialization::ReadVersioned(stream, m_actionsTaken, version, 5, false);
    stream >> m_name;
    stream >> m_ownerName;
    Serialization::EnumFromStream(stream, m_requestPriority.edit());
    Serialization::EnumFromStream(stream, m_recruitPriority.edit());
    stream >> m_treeId;
    Serialization::ReadVersioned(stream, m_operationId.edit(), version, 3, GameCore::INVALID_ID);
    InitializeTreeId(m_treeId.get());
    if (version < 3) {
        GameCore::AI::Operation::Operation* treeOp =
            player.GetMilitaryAI().GetOperationForTree(m_controlId.get());
        m_operationId = treeOp ? treeOp->GetControlId() : GameCore::INVALID_ID;
    }
    Serialization::ReadVersioned(stream, m_presentValue.edit(), version, 4, FixedPointT<8>(0));
    stream >> m_trigger;
    stream >> m_actionStates;
    stream >> m_decisionStates;
    stream >> m_definitions;
    SyncDefsToBlackboard();
    stream >> m_managedContracts;
}

// Linux XP2 RVA 0x26b3d60
BehaviorTree::BehaviorTree()
    : m_syncArchive(*this, "BehaviorTree", AutoVariable::GetSyncManager()),
      m_numNodes("m_numNodes", m_syncArchive, 0u, false),
      m_definitions("m_definitions", m_syncArchive),
      m_decisionStates("m_decisionStates", m_syncArchive),
      m_actionStates("m_actionStates", m_syncArchive),
      m_parent(nullptr),
      m_isActive("m_isActive", m_syncArchive, false, false),
      m_isTemporary("m_isTemporary", m_syncArchive, false, false),
      m_markForDestroy("m_markForDestroy", m_syncArchive, false, false),
      m_allowRecruiting("m_allowRecruiting", m_syncArchive, true, false),
      m_actionsTaken("m_actionsTaken", m_syncArchive, false, false),
      m_controlId("m_controlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_treeId("m_treeId", m_syncArchive, GameCore::INVALID_ID, false),
      m_requestPriority("m_requestPriority", m_syncArchive, Control::ControlPriority(-1), false),
      m_recruitPriority("m_recruitPriority", m_syncArchive, Control::ControlPriority(-1), false),
      m_presentValue("m_presentValue", m_syncArchive, FixedPointT<8>(0), false),
      m_callbacks(this),
      m_treeManager(nullptr),
      m_onRequestUnitHandle(),
      m_ownerName("m_ownerName", m_syncArchive),
      m_name("m_name", m_syncArchive),
      m_trigger("m_trigger", m_syncArchive),
      m_operationId("m_operationId", m_syncArchive, GameCore::INVALID_ID, false),
      m_managedContracts("m_managedContracts", m_syncArchive) {
    if (!s_UpdateFunctionsInitialized) InitializeUpdateFunctions();
    m_definitions.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&BehaviorTree::SynchronizeDefinitions));
}

// Linux XP2 RVA 0x26b5ea0
void BehaviorTree::Uninitialize() {
    auto& contracts = m_managedContracts.edit();
    for (auto& contract : contracts) {
        if (contract.get() && contract->GetOwner() == GetControlId()) {
            contract->CancelContract();
            contract.Release();
        }
    }
    m_managedContracts.edit().clear();

    if (m_treeManager && m_treeManager->GetOwner()) {
        GameCore::AI::Control::Manager* control = &m_treeManager->GetOwner()->GetAiControlManager();
        if (m_controlId != GameCore::INVALID_ID) {
            if (auto* controller = control->Find(m_controlId.get())) {
                if (&controller->GetCallbacks() == &m_callbacks)
                    control->DestroyController(m_controlId.get());
            }
        }
        m_treeManager->GetOwner()->GetSignals().OnRequestUnits.Unsubscribe(m_onRequestUnitHandle);
    }

    for (auto& definition : m_definitions.edit())
        definition.Data.UninitializeData(definition.NodeType);
    m_definitions.edit().clear();
    m_decisionStates.edit().clear();
    m_actionStates.edit().clear();
    m_numNodes = 0;
    m_parent = nullptr;
    m_isActive = false;
    m_isTemporary = false;
    m_markForDestroy = false;
    m_allowRecruiting = true;
    m_actionsTaken = false;
    m_controlId = GameCore::INVALID_ID;
    m_treeId = GameCore::INVALID_ID;
    m_requestPriority = Control::ControlPriority(-1);
    m_recruitPriority = Control::ControlPriority(-1);
    m_ownerName.edit().Empty();
    m_name.edit().Empty();
    m_treeManager = nullptr;
    if (auto* operation = EditOperation()) {
        operation->Uninitialize();
        m_operationId = GameCore::INVALID_ID;
    }
}

// Linux XP2 RVA 0x26b6300
void BehaviorTree::InitializeSignals() {
    m_onRequestUnitHandle = m_treeManager->GetOwner()->GetSignals().OnRequestUnits.Subscribe(
        GameCore::Message::Slot<BehaviorTree, GameCore::IdList, Control::ControlPriority,
                                int, bool, GameCore::IDType>(this, &BehaviorTree::ReleaseUnits));
}

// Linux XP2 RVA 0x26b6520
void BehaviorTree::Reset(Control::ControlPriority priority, bool firstActivation) {
    if (m_requestPriority == priority) {
        char* actionsBegin = reinterpret_cast<char*>(m_actionStates.edit().begin());
        char* actionsEnd = reinterpret_cast<char*>(m_actionStates.edit().end());
        if (actionsEnd - actionsBegin != 0) std::memset(actionsBegin, 0, actionsEnd - actionsBegin);
        m_isActive = false;
        if (m_treeManager) m_treeManager->EditBlackboard().CleanJobs();

        for (auto& contract : m_managedContracts.edit()) {
            if (contract == nullptr ||
                contract->GetProgress() == Control::Contract::ContractProgress::CP_INVALID)
                contract.Release();
        }
        m_managedContracts.edit().erase(
            std::remove(m_managedContracts.edit().begin(), m_managedContracts.edit().end(), nullptr),
            m_managedContracts.edit().end());
        m_actionsTaken = false;
    }
}

// Linux XP2 RVA 0x26b66b0
bool BehaviorTree::Update(Control::ControlPriority priority) {
    if (!m_numNodes.get()) return true;
    if (!m_treeManager) return true;
    if (m_requestPriority == priority && !m_markForDestroy.get()) {
        GameCore::Player::Instance* owner = m_treeManager->GetOwner();
        if (m_actionStates.get()[0] != ACTION_STATE::BT_READY &&
            m_actionStates.get()[0] != ACTION_STATE::BT_DEFERRED)
            return m_actionStates.get()[0] != ACTION_STATE::BT_READY;

        for (unsigned int i = 0; i < m_numNodes.get();) {
            m_actionStates.edit()[i] = UpdateNode(i, *owner, m_definitions.edit()[i], m_decisionStates.edit()[i]);
            if (m_actionStates.get()[i] == ACTION_STATE::BT_ERROR)
                m_actionStates.edit()[0] = ACTION_STATE::BT_ERROR;
            i = Next(i);
        }

        ACTION_STATE topActionState = m_actionStates.get()[0];
        switch (topActionState) {
        case ACTION_STATE::BT_READY:
        case ACTION_STATE::BT_DEFERRED:
        case ACTION_STATE::BT_ERROR:
            break;
        default:
            DoGameCoreActions(priority);
            m_actionsTaken = true;
        }
        return topActionState != ACTION_STATE::BT_DEFERRED;
    }
    return true;
}

// Linux XP2 RVA 0x26b6890
ACTION_STATE BehaviorTree::UpdateNode(unsigned int index, const GameCore::Player::Instance& owner,
                                      NodeDefinition& definition, DecisionState& decision) {
    unsigned int parentIndex = m_decisionStates.get()[index].Parent;
    bool runFromDeferred = true;
    if (parentIndex == index || m_actionStates.get()[parentIndex] != ACTION_STATE::BT_DEFERRED)
        runFromDeferred = false;

    ACTION_STATE selectorState;
    switch (definition.NodeShape) {
    case NODE_SHAPE::NS_PARENT:
        if (!s_SelectorUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        selectorState = s_SelectorUpdateFunctions[definition.NodeType](decision, definition.Data);
        return runFromDeferred ? ACTION_STATE::BT_DEFERRED : selectorState;
    case NODE_SHAPE::NS_DECORATOR:
        if (!s_DecoratorUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        selectorState = s_DecoratorUpdateFunctions[definition.NodeType](
            decision, definition.Data, owner, *this);
        return runFromDeferred ? ACTION_STATE::BT_DEFERRED : selectorState;
    case NODE_SHAPE::NS_LEAF:
        if (!s_LeafUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        selectorState = s_LeafUpdateFunctions[definition.NodeType](definition.Data, owner, *this);
        return runFromDeferred ? ACTION_STATE::BT_DEFERRED : selectorState;
    case NODE_SHAPE::NS_DECISION:
    case NODE_SHAPE::NS_SUBTREE: {
        if (!s_DecisionUpdateFunctions[definition.NodeType]) return ACTION_STATE::BT_ERROR;
        selectorState = s_DecisionUpdateFunctions[definition.NodeType](
            definition.Data, m_actionStates.get()[index], runFromDeferred, owner, *this);
        return runFromDeferred ? ACTION_STATE::BT_DEFERRED : selectorState;
    }
    default:
        return ACTION_STATE::BT_ERROR;
    }
}

// Linux XP2 RVA 0x26b6a20
unsigned int BehaviorTree::Next(unsigned int index) {
    DecisionState& currentDecision = m_decisionStates.edit()[index];
    const unsigned int nextIndex = s_NextIndexFunctions[m_definitions.get()[index].NodeType](
        index, currentDecision);
    const unsigned int parentsNextIndex = ParentUpdate(index);
    return nextIndex > parentsNextIndex ? nextIndex : parentsNextIndex;
}

// Linux XP2 RVA 0x26b6a90
void BehaviorTree::DoGameCoreActions(Control::ControlPriority priority) {
    if (priority != m_requestPriority.get() || m_actionsTaken.get()) return;

    GameCore::Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu);
    for (unsigned int i = 0; i < m_numNodes.get(); ++i) {
        const NodeDefinition& definition = m_definitions.get()[i];
        const NODE_TYPE nodeType = definition.NodeType;
        if (!s_ExecuteFunctions[nodeType]) continue;
        if (m_actionStates.get()[i] == ACTION_STATE::BT_SUCCESS ||
            m_actionStates.get()[i] == ACTION_STATE::BT_RUNNING) {
            s_ExecuteFunctions[nodeType](m_definitions.edit()[i].Data, *this, *m_treeManager,
                                         *m_treeManager->GetOwner());
        }
    }

    if (!m_markForDestroy.get() &&
        (!m_isTemporary.get() || GetActionState() == ACTION_STATE::BT_RUNNING ||
         GetActionState() == ACTION_STATE::BT_READY))
        ReleaseUnusedUnits();
    m_actionsTaken = true;
}

// Linux XP2 RVA 0x26b6c40
void BehaviorTree::ReleaseUnusedUnits() {
    GameCore::Player::Instance* owner = m_treeManager->GetOwner();
    GameCore::IdList myUnits;
    if (!owner->IsHuman()) {
        owner->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
        GameCore::IdList::iterator it = myUnits.begin();
        while (it != myUnits.end()) {
            GameCore::Unit::Instance* unit = owner->GetUnits().Find(*it);
            if (unit && !unit->HasProcessedTurn()) {
                if (m_allowRecruiting.get() && m_operationId == GameCore::INVALID_ID)
                    unit->SetAiController(GameCore::INVALID_ID);
                else
                    unit->SetProcessedTurn(true);
            }
            ++it;
        }
    }
}

// Linux XP2 RVA 0x26b6d70
GameCore::IdList BehaviorTree::ReleaseUnits(Control::ControlPriority priority, int value,
                                            bool steal, GameCore::IDType requestor) {
    GameCore::IdList ownedUnits;
    GameCore::IdList releasedUnits;
    if (!m_treeManager) return ownedUnits;
    if (!m_treeManager->GetOwner()) return ownedUnits;
    if (requestor != m_controlId.get() && (CanRecruit() || steal)) {
        if (m_requestPriority.get() < priority ||
            (CanRecruit() && m_requestPriority.get() == priority && m_presentValue.get().AsInt() < value)) {
            m_treeManager->GetOwner()->GetAiControlManager().GetMyUnits(m_controlId.get(), ownedUnits);
            const GameCore::Player::Units& playerUnits = m_treeManager->GetOwner()->GetUnits();
            for (unsigned int& unitId : ownedUnits) {
                GameCore::Unit::Instance *const & unit = playerUnits.Find(unitId);
                if (unit && !unit->IsDelayedDeath() && unit->GetFormation()->GetUnitCount() == 1)
                    releasedUnits.push_back(unitId);
            }
        }
    }
    return releasedUnits;
}

// Linux XP2 RVA 0x26b72b0
unsigned int BehaviorTree::ParentUpdate(unsigned int index) {
    unsigned int parent = m_decisionStates.get()[index].Parent;
    if (parent >= index) return 0;

    NODE_TYPE nodeType = m_definitions.get()[parent].NodeType;
    switch (m_definitions.get()[parent].NodeShape) {
    case NODE_SHAPE::NS_PARENT:
    case NODE_SHAPE::NS_DECORATOR:
        if (!s_SelectorParentFunctions[nodeType]) return 0;
        parent = s_SelectorParentFunctions[nodeType](
            m_actionStates.edit()[parent], m_actionStates.edit()[index], index,
            m_definitions.edit()[parent].Data, m_decisionStates.edit()[parent]);
        break;
    default:
        return 0;
    }
    if (parent != 0)
        return parent > ParentUpdate(m_decisionStates.get()[index].Parent)
            ? parent : ParentUpdate(m_decisionStates.get()[index].Parent);
    return 0;
}

// Linux XP2 RVA 0x26b5c90
BehaviorTree::~BehaviorTree() {
    Uninitialize();
}

// Linux XP2 RVA 0x26b61d0
void BehaviorTree::Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype) {
    m_numNodes = numNodes;
    if (m_numNodes.get()) {
        m_definitions.edit().resize(numNodes);
        m_decisionStates.edit().resize(numNodes);
        m_actionStates.edit().resize(numNodes, ACTION_STATE::BT_READY);
        std::memset(m_definitions.edit().data(), 0, sizeof(NodeDefinition) * numNodes);
        std::memset(m_decisionStates.edit().data(), 0, sizeof(DecisionState) * numNodes);
    } else {
        m_definitions.edit().clear();
        m_decisionStates.edit().clear();
        m_actionStates.edit().clear();
    }
    m_treeManager = &manager;
    if (!isPrototype) InitializeSignals();
}

// Linux XP2 RVA 0x26b63a0
void BehaviorTree::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x26b63f0
void BehaviorTree::InitializeTreeId(IDType index) {
    m_treeId = index;
    const Player::ComponentID id{m_treeManager->GetOwner()->GetID(), index, Player::ComponentID::AI_BEHAVIORTREE};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(5);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x26b6480
Operation::Operation* BehaviorTree::EditOperation() {
    if (m_treeManager) return m_treeManager->GetOwner()->GetMilitaryAI().EditOperation(m_operationId.get());
    return nullptr;
}

// Linux XP2 RVA 0x26b5c20
void BehaviorTree::SynchronizeDefinitions(FAutoVariableBase* nodeDefs) {
    const Player::ComponentID id(nodeDefs->GetOwnerID());
    const PlayerTypes owner = id.GetPlayer();
    if (auto* tree = Player::Manager::GetInstance().GetPlayer(owner).GetBehaviorTreeManager().FindById(id.GetID())) tree->SyncDefsToBlackboard();
}

// Linux XP2 RVA 0x26b64b0
void BehaviorTree::AddToAiControl(Player::Instance& player, Control::ControlPriority priority) {
    if (auto* controller = player.GetAiControlManager().CreateController(&m_callbacks)) {
        controller->SetRunPriority(priority);
        m_controlId = controller->GetID();
    }
    m_requestPriority = priority;
}

// Linux XP2 RVA 0x26b6f50
bool BehaviorTree::CheckForDestroy(Control::ControlPriority priority) {
    if (priority == m_requestPriority.get()) {
        if (m_markForDestroy.get() ||
            (m_isTemporary.get() && GetActionState() != ACTION_STATE::BT_RUNNING &&
             GetActionState() != ACTION_STATE::BT_READY)) {
            m_treeManager->DestroyTree(m_treeId.get(), m_operationId.get());
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x26b6fc0
GameCore::AI::BehaviorTree::BehaviorTree * BehaviorTree::GetChildTree(int i) {
    return nullptr;
}

// Linux XP2 RVA 0x26b7030
const Operation::Operation* BehaviorTree::GetOperation() const {
    if (m_treeManager) return m_treeManager->GetOwner()->GetMilitaryAI().GetOperation(m_operationId.get());
    return nullptr;
}

// Linux XP2 RVA 0x26b7000
void BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    m_operationId = operation->GetControlId();
}

// Linux XP2 RVA 0x26b7060
void BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    m_managedContracts.edit().push_back(contract);
}

// Linux XP2 RVA 0x26b7080
Control::Handle BehaviorTree::GetContract(IDType id) {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b7110
const Control::Handle BehaviorTree::GetContract(IDType id) const {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b71a0
void BehaviorTree::RemoveContract(IDType id) {
    m_managedContracts.edit().erase(
        std::remove_if(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
                       [&id](const Control::Handle& contract) { return contract->GetId() == id; }),
        m_managedContracts.edit().end());
}

// Linux XP2 RVA 0x26b7460
void BehaviorTree::SyncDefsToBlackboard() {
    if (!m_treeManager) return;
    for (auto& def : m_definitions.edit())
        def.Data.SyncNodeData(def.NodeType, m_treeManager->EditBlackboard());
}

} // namespace GameCore::AI::BehaviorTree

#include "Reconstruction/inc/AutoVariableBodies.hpp"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

namespace Serialization {

// Linux XP2 RVA 0x26b38b0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26b3a40
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b74f0
void BehaviorTree::LogNode(Interfaces::ILogFile1* log, const NodeDefinition& def, const NodeData& data,
                           ACTION_STATE result) {
    if (!log) return;
    ::String::Basic text;
    if (Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(def.NodeType))->GetNodeType()) {
        log->Message("%d, %d, %s, %s, %s, %s, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     m_treeManager->GetOwner()->GetID(), m_ownerName.get().c_str(), m_name.get().c_str(),
                     ACTION_STATE_NAMES[static_cast<int>(result)],
                     Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(def.NodeType))->GetNodeType(),
                     s_LogFunctions[def.NodeType](data, result, *this, text));
    }
}

// Linux XP2 RVA 0x26b3d20
BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(BehaviorTree* tree)
    : m_parent(tree) {}

// Linux XP2 RVA 0x26b6fb0
int BehaviorTree::CreateChildTree(const ::String::Basic & treeName, const char * tags) {
    return -1;
}

// Linux XP2 RVA 0x26b6fd0
GameCore::AI::BehaviorTree::BehaviorTree & BehaviorTree::GetNextChild() {
    return *this;
}

// Linux XP2 RVA 0x26b6fe0
const Blackboard& BehaviorTree::GetBlackboard() const {
    return m_treeManager->GetBlackboard();
}

// Linux XP2 RVA 0x26b6ff0
Blackboard& BehaviorTree::EditBlackboard() {
    return m_treeManager->EditBlackboard();
}

} // namespace GameCore::AI::BehaviorTree
