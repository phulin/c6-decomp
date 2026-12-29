#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2b06130
OStream& operator<<(OStream& stream, const GameCore::Player::Goody_Hut& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, &value.m_aiPlayerGoodies.get().front(),
                        GameCore::Definitions::GetGoodyHutDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2b06180
IStream& operator>>(IStream& stream, GameCore::Player::Goody_Hut& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiPlayerGoodies.edit().front(),
                       GameCore::Definitions::GetGoodyHutDefinitions());
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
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
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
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
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include <cstring>
#include <memory>
#include <vector>

// GetNewType (0x2b06390) uses the goody collection without exception cleanup.
template GameCore::Definition::GoodyHut* const& std::vector<GameCore::Definition::GoodyHut*>::operator[](size_t) const;
// Updating the player count at 0x2b0684e can still unwind both weighted vectors.

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b061d0
Goody_Hut::Goody_Hut(GameCore::Player::Instance * pkParent)
    : m_syncArchive(*this, "PlayerGoodyHut", AutoVariable::GetSyncManager()),
      m_pkParent(pkParent),
      m_aiPlayerGoodies("m_aiPlayerGoodies", m_syncArchive) {}

// Linux XP2 RVA 0x2b06380
void Goody_Hut::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b06320
void Goody_Hut::Reset() {
    m_applyingGoody = false;
    m_aiPlayerGoodies.edit().clear();
    m_aiPlayerGoodies.edit().resize(Definitions::GetGoodyHutDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2b062b0
void Goody_Hut::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_pkParent = pkPlayer;
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(pkPlayer->GetID(), 0, ComponentID::PLAYER_GOODYHUT);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Reset();
}

// Linux XP2 RVA 0x2b06390
GameCore::Definition::GoodyHutSubTypeReference Goody_Hut::GetNewType(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot,
    GameCore::ImprovementTypes goodyHutType) {
    int iNumGoodies = Definitions::GetGoodyHutDefinitions().GetCount();
    const GameCore::Definition::GoodyHutCollection & kGoodyTypes = Definitions::GetGoodyHutDefinitions();
    const GameCore::Definition::ImprovementCollection & kImprovementTypes = Definitions::GetImprovementDefinitions();
    GameCore::Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<int, 20> aHuts;

    for (int iI = 0; iI < iNumGoodies; ++iI) {
        if (kGoodyTypes.At(iI)->GetImprovementReference() != nullptr &&
            kGoodyTypes.At(iI)->GetImprovementReference()->GetCollectionIndex() !=
                static_cast<unsigned int>(goodyHutType)) {
            continue;
        }

        FixedPointT<8> xWeight = FixedPointT<8>(iNumGoodies) *
            FixedPointT<8>(kGoodyTypes.At(iI)->GetWeight());
        int iValid = 0;
        int iNumSubGoodies = kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().GetCount();
        for (int iJ = 0; iJ < iNumSubGoodies; ++iJ) {
            int iSubWeight = kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().At(iJ)->GetWeight();
            const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                kGoodyTypes.At(iI)->GetSubTypeGoodyHutCollection().At(iJ);
            if (iSubWeight > 0 && kSubType != nullptr && IsValid(kSubType, pkUnit, pkPlot)) {
                ++iValid;
            }
        }

        if (xWeight > FixedPointT<8>(0) && iValid > 0) {
            for (int iJ = 0; iJ < m_aiPlayerGoodies.get()[iI]; ++iJ) {
                if (xWeight < FixedPointT<8>(2)) {
                    xWeight = 1;
                } else {
                    xWeight = xWeight / FixedPointT<8>(2);
                }
            }
            aHuts.push_back(iI, xWeight.Round());
        }
    }

    if (aHuts.size() > 0) {
        int iChoice = aHuts.ChooseByWeight(&rndFcn, "Choosing a Goody Hut Type");
        if (kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().GetCount() > 0) {
            GameCore::Utilities::WeightedVector<int, 20> aSubTypes;
            int iNumSubTypes = kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().GetCount();
            for (int iI = 0; iI < iNumSubTypes; ++iI) {
                int iWeight = kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iI)->GetWeight();
                const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                    kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iI);
                if (iWeight > 0 && kSubType != nullptr && IsValid(kSubType, pkUnit, pkPlot)) {
                    aSubTypes.push_back(iI, iWeight);
                }
            }

            if (aSubTypes.size() > 0) {
                int iSubChoice = aSubTypes.ChooseByWeight(&rndFcn, "Choosing a Sub Type");
                const GameCore::Definition::GoodyHutSubTypeReference & kSubType =
                    kGoodyTypes.At(iChoice)->GetSubTypeGoodyHutCollection().At(iSubChoice);
                int iPreviousGoodies = m_aiPlayerGoodies.get()[iChoice];
                int & iPlayerGoodies = m_aiPlayerGoodies.edit()[iChoice];
                iPlayerGoodies = iPreviousGoodies + 1;
                return kSubType;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b068e0
bool Goody_Hut::IsValid(const GameCore::Definition::GoodyHutSubTypeReference & kSubType,
                        GameCore::Unit::Instance * pkUnit,
                        const GameCore::Map::Plot::Instance * pkPlot) {
    if (pkUnit) {
        GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        const GameCore::Configuration::Game::Instance * const pconfig = Context::Globals::GetConfiguration();
        bool bIgnore = Initializer::GetIgnoreGoodyHutTurn(*pconfig);

        if (!bIgnore && kSubType->GetTurn() > 0 &&
            pGame->GetCurrentGameTurn() < Rules::Economic::Get().AdjustForGameSpeed(kSubType->GetTurn())) {
            return false;
        }
        if (kSubType->IsMinOneCity() && kPlayer.GetStats().GetNumCities() < 1) return false;
        if (kSubType->IsUpgradeUnit() &&
            !Rules::Units::Get().CanUpgradeUnitWithGoodyHut(pkUnit)) return false;
        if (kSubType->IsExperience() && !pkUnit->GetExperience().CanEarnExperience(nullptr)) return false;

        int iMax = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        if (kSubType->GetHeal() > 0 && pkUnit->GetDamage() < iMax / kSubType->GetHeal()) return false;

        GameCore::PlotCoord kLocation = pkUnit->GetLocation();
        GameCore::BuildingTypes eNearestBuilding;
        int iNearestSlot;
        if (kSubType->IsRelic() &&
            !m_pkParent->GetReligion().GetNearestRelicSlot(kLocation, eNearestBuilding, iNearestSlot)) return false;
        if (kSubType->IsTrader()) {
            int routesAllowed = m_pkParent->GetTrade().GetOutgoingRouteCapacity();
            int routesUsed = GameCore::Trade::Manager::Get().CountOutgoingRoutes(m_pkParent->GetID());
            if (routesAllowed <= routesUsed) return false;
        }

        const auto * const pkGoodyXP2Info = Definitions::GetGoodyHutSubType_XP2Definitions().Find(
            kSubType->GetSubTypeGoodyHutHash());
        if (pkGoodyXP2Info) {
            if (pkGoodyXP2Info->IsCityState()) {
                bool bMetCityState = false;
                for (const GameCore::PlayerTypes & player : Player::Manager::GetInstance().GetAliveMinorIDs()) {
                    if (kPlayer.GetDiplomacy().HasMet(player) == true) {
                        bMetCityState = true;
                        break;
                    }
                }
                if (!bMetCityState) return false;
            }
            if (pkGoodyXP2Info->IsStrategicResources()) {
                const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
                bool bValidResource = false;
                for (GameCore::Definition::Resource * kRes : kResources) {
                    if (kRes->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) continue;
                    GameCore::ResourceTypes eResource =
                        static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
                    if (!kPlayer.GetResources().IsResourceVisible(eResource)) continue;
                    int iCap = kPlayer.GetResources().GetResourceStockpileCap(eResource);
                    if (kPlayer.GetResources().GetResourceAmount(
                            eResource, static_cast<GameCore::ResourceOwnershipTypes>(0), true) < iCap) {
                        bValidResource = true;
                    }
                }
                if (!bValidResource) return false;
            }
        }
        return true;
    }

    if (pkPlot) {
        if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return false;
        GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(pkPlot->GetOwner());
        GameCore::Game::Instance * pGame = Context::Globals::GetGame();
        const GameCore::Configuration::Game::Instance * const pconfig = Context::Globals::GetConfiguration();
        bool bIgnore = Initializer::GetIgnoreGoodyHutTurn(*pconfig);
        if (kSubType->IsRequiresUnit()) return false;
        if (!bIgnore && kSubType->GetTurn() > 0 &&
            pGame->GetCurrentGameTurn() < Rules::Economic::Get().AdjustForGameSpeed(kSubType->GetTurn())) return false;
        if (kSubType->IsMinOneCity() && kPlayer.GetStats().GetNumCities() <= 0) return false;
        GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        GameCore::BuildingTypes eNearestBuilding;
        int iNearestSlot;
        if (kSubType->IsRelic() &&
            !m_pkParent->GetReligion().GetNearestRelicSlot(kLocation, eNearestBuilding, iNearestSlot)) return false;
        if (kSubType->IsTrader()) {
            int routesAllowed = m_pkParent->GetTrade().GetOutgoingRouteCapacity();
            int routesUsed = GameCore::Trade::Manager::Get().CountOutgoingRoutes(m_pkParent->GetID());
            if (routesAllowed <= routesUsed) return false;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b07300
static void VisualizeGoodyBonus(GameCore::Player::ComponentID kComponentID,
                                const GameCore::PlotCoord & kLocation,
                                const GameCore::Definition::GoodyHutSubType * pkSubType,
                                GameCore::UnitTypes eUnit, int iAmount) {
    if (kComponentID.GetPlayer() == GameCore::PlayerTypes(-1)) return;
    if (!Context::Globals::ObserverCanSeePlayer(kComponentID.GetPlayer())) return;

    const GameCore::Definition::GoodyHutSubType_XP2 * const pkGoodyXP2Info =
        Definitions::GetGoodyHutSubType_XP2Definitions().Find(pkSubType->GetSubTypeGoodyHutHash());
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(kComponentID.GetPlayer());
    if (iAmount > 0 && pkGoodyXP2Info && pkGoodyXP2Info->IsStrategicResources()) {
        GameCore::ResourceTypes eBestResource = static_cast<GameCore::ResourceTypes>(-1);
        GameCore::EraTypes eBestEra = static_cast<GameCore::EraTypes>(-1);
        const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
        for (GameCore::Definition::Resource * kRes : kResources) {
            if (kRes->GetResourceClassTypeHash() != 0xc163880au) continue;
            const GameCore::ResourceTypes eResource =
                static_cast<GameCore::ResourceTypes>(kRes->GetCollectionIndex());
            if (!kPlayer.GetResources().IsResourceVisible(eResource)) continue;
            const int iCap = kPlayer.GetResources().GetResourceStockpileCap(eResource);
            if (kPlayer.GetResources().GetResourceAmount(
                    eResource, static_cast<GameCore::ResourceOwnershipTypes>(0), true) >= iCap) continue;

            const char * const prereqTech = kRes->GetPrereqTech();
            if (eBestResource != static_cast<GameCore::ResourceTypes>(-1)) {
                GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(-1);
                if (prereqTech) {
                    const GameCore::TechTypes resTech = static_cast<GameCore::TechTypes>(
                        kRes->GetPrereqTechReference()->GetCollectionIndex());
                    const GameCore::Definition::Technology * const & pTech =
                        Definitions::GetTechnologyDefinitions().Find(static_cast<unsigned int>(resTech));
                    if (pTech) {
                        const GameCore::Definition::Era * const pEra = pTech->GetEraReference();
                        if (pEra) eEra = static_cast<GameCore::EraTypes>(pEra->GetEraTypeHash());
                    }
                }
                const GameCore::EraTypes eMaxEra = Rules::Era::Get().GetMaxEra(eBestEra, eEra);
                if (eMaxEra == eEra) {
                    eBestResource = eResource;
                    eBestEra = eEra;
                }
            } else {
                eBestEra = static_cast<GameCore::EraTypes>(-1);
                if (prereqTech) {
                    GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(-1);
                    const GameCore::TechTypes resTech = static_cast<GameCore::TechTypes>(
                        kRes->GetPrereqTechReference()->GetCollectionIndex());
                    const GameCore::Definition::Technology * const & pTech =
                        Definitions::GetTechnologyDefinitions().Find(static_cast<unsigned int>(resTech));
                    if (pTech) {
                        const GameCore::Definition::Era * const pEra = pTech->GetEraReference();
                        if (pEra) eEra = static_cast<GameCore::EraTypes>(pEra->GetEraTypeHash());
                    }
                    eBestEra = eEra;
                }
                eBestResource = eResource;
            }
        }

        if (eBestResource != static_cast<GameCore::ResourceTypes>(-1)) {
            const GameCore::Definition::Resource * const pkResourceInfo =
                Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(eBestResource));
            Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
            szString << iAmount << pkResourceInfo->GetTypeName() << pkResourceInfo->GetName();
            Reporting::Event::Send(0x45b517d6u, kComponentID,
                                   kLocation, szString);
        }
    } else if (static_cast<int>(eUnit) != -1 && iAmount > 0) {
        const GameCore::Definition::Unit * const pkDef =
            Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(eUnit));
        if (!pkDef) return;
        const char * cName = pkDef->GetName();
        if (!cName) return;
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        szString << iAmount << cName;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iAmount)),
                               kComponentID, kLocation, szString);
    } else if (iAmount > 0) {
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        szString << iAmount;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iAmount)),
                               kComponentID, kLocation, szString);
    } else {
        Localization::String szString = Localization::Lookup(pkSubType->GetDescription());
        Reporting::Event::Send(0x45b517d6u, kComponentID,
                               kLocation, szString);
    }
}

// Linux XP2 RVA 0x2b06db0
void Goody_Hut::ApplyGoodyHut(GameCore::Unit::Instance * pkUnit,
                              const GameCore::Map::Plot::Instance * pkPlot,
                              GameCore::ImprovementTypes goodyHutType) {
    if (m_applyingGoody) return;
    m_applyingGoody = true;
    GameCore::Definition::GoodyHutSubTypeReference kGoodyTypes =
        GetNewType(pkUnit, pkPlot, goodyHutType);
    if (!kGoodyTypes) return;

    GameCore::GoodyHutTypes eGoodyChosen =
        static_cast<GameCore::GoodyHutTypes>(kGoodyTypes->GetCollectionIndex());
    GameEffects::DatabaseUtility & databaseUtility =
        Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = databaseUtility.GetGoodyHutSql();
    GameEffects::ModifierDefinitionReferenceList modifiers =
        databaseUtility.GetModifierDefinitions(modQuery, kGoodyTypes->GetSubTypeGoodyHut());
    int iAmount = -1;
    GameCore::YieldTypes eYield = GameCore::YieldTypes::NO_YIELD;
    GameCore::UnitTypes eUnit = GameCore::UnitTypes::NO_UNIT;
    for (const std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
        GameEffects::ArgumentProcessor args(
            mod->GetArguments(), GameEffects::ModifierObjectReference());
        iAmount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
        eUnit = static_cast<GameCore::UnitTypes>(args.GetDefinitionIndex(
            "UnitType", Definitions::GetUnitDefinitions(), -1));
        eYield = static_cast<GameCore::YieldTypes>(args.GetDefinitionIndex(
            "YieldType", Definitions::GetYieldDefinitions(), -1));
        if (eYield == GameCore::YIELD_FAITH || eYield == GameCore::YIELD_GOLD) {
            iAmount = Rules::Economic::Get().AdjustForGameSpeed(iAmount);
        }
    }

    if (pkUnit) {
        Unit::Placement::CompleteMovement(pkUnit);
        VisualizeGoodyBonus(pkUnit->GetComponentID(), pkUnit->GetLocation(), kGoodyTypes, eUnit, iAmount);
        auto * pGame = Context::Globals::GetGame();
        auto & signal = pGame->GetSignals().OnUnitTriggerGoodyHut;
        signal.Dispatch(pkUnit, eGoodyChosen);
        if (pkUnit->IsHuman()) {
            const char * promotionClass = pkUnit->GetDefinition()->GetPromotionClass();
            if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_RECON") == 0) {
                int iExperienceFromGoodyHut = Context::Globals::GetParameters()->EXPERIENCE_ACTIVATE_GOODY_HUT();
                FixedPointT<8> xXPModifier = pkUnit->GetExperience().GetExperienceModifier(false);
                FixedPointT<8> xModifiedXP = xXPModifier * FixedPointT<8>(iExperienceFromGoodyHut);
                pkUnit->EditExperience().ChangeExperience(xModifiedXP.AsInt());
            }
            pkUnit->EditExperience().CheckPromoteNotification();
        }
        Reporting::Event::Send(0xc08fc0f9, pkUnit->GetComponentID(),
                               Utilities::MakeHash(kGoodyTypes->GetGoodyHut()),
                               Utilities::MakeHash(kGoodyTypes->GetSubTypeGoodyHut()));
    } else if (pkPlot && pkPlot->GetOwner() != GameCore::PlayerTypes(-1)) {
        auto & kPlayer = Context::Globals::GetPlayer(pkPlot->GetOwner());
        if (pkPlot->GetCityAttributes().GetOwningCity() != ComponentID(nullptr)) {
            GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * pkCity = City::CManager::GetCity(kPlotCity);
            if (pkCity) {
                VisualizeGoodyBonus(pkCity->GetComponentID(), pkPlot->GetLocation(), kGoodyTypes, eUnit, iAmount);
                auto * pGame = Context::Globals::GetGame();
                auto & signal = pGame->GetSignals().OnPlotTriggerGoodyHut;
                signal.Dispatch(pkPlot, eGoodyChosen);
                Reporting::Event::Send(0xc08fc0f9, pkCity->GetComponentID(),
                                       Utilities::MakeHash(kGoodyTypes->GetGoodyHut()),
                                       Utilities::MakeHash(kGoodyTypes->GetSubTypeGoodyHut()));
            }
        }
    }
    m_applyingGoody = false;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Goody_Hut::~Goody_Hut() = default;
}
