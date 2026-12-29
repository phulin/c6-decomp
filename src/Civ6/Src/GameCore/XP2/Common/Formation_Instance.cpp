#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x293b440
OStream& operator<<(OStream& stream, const GameCore::Formation::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_eOwner;
    stream << value.m_xMovesRemaining;
    EnumToStream(stream, value.m_eDomain);
    stream << value.m_bIsEmbarked;
    stream << value.m_bCanEmbark;
    stream << value.m_bCanAttack;
    stream << value.m_bIsRangedCombat;
    stream << value.m_bCanCapture;
    stream << value.m_bHasMoved;
    stream << value.m_bHasMovedIntoZOC;
    stream << value.m_bIgnoresZOC;
    stream << value.m_kLastPath;
    stream << value.m_kLastPathCacheLocation;
    stream << value.m_kUnitIDList;
    return stream;
}

// Linux XP2 RVA 0x293b560
IStream& operator>>(IStream& loadFrom, GameCore::Formation::Instance& writeTo) {
    int version;
    loadFrom >> version;
    loadFrom >> writeTo.m_id;
    loadFrom >> writeTo.m_kLocation;
    loadFrom >> writeTo.m_eOwner;
    loadFrom >> writeTo.m_xMovesRemaining;
    EnumFromStream(loadFrom, writeTo.m_eDomain.edit());
    loadFrom >> writeTo.m_bIsEmbarked;
    loadFrom >> writeTo.m_bCanEmbark;
    loadFrom >> writeTo.m_bCanAttack;
    loadFrom >> writeTo.m_bIsRangedCombat;
    loadFrom >> writeTo.m_bCanCapture;
    loadFrom >> writeTo.m_bHasMoved;
    loadFrom >> writeTo.m_bHasMovedIntoZOC;
    loadFrom >> writeTo.m_bIgnoresZOC;
    loadFrom >> writeTo.m_kLastPath;
    loadFrom >> writeTo.m_kLastPathCacheLocation;
    loadFrom >> writeTo.m_kUnitIDList;
    writeTo.m_bEvaluatingOperation = false;
    writeTo.m_pPlayer = writeTo.m_eOwner != GameCore::PlayerTypes(-1)
        ? &GameCore::Context::Globals::GetPlayer(writeTo.m_eOwner.get())
        : nullptr;
    writeTo.m_syncArchive.SetID(writeTo.GetComponentID().GetBits());
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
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
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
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
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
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

namespace GameCore::Formation {

template<class T, class... Args>
T GetFormationsMoves(const GameCore::Player::Units & kUnits, const UnitIDList & kUnitIDList,
                     T (GameCore::Unit::Instance::*query)(Args...) const, Args... args) {
    T minimum(9001);
    T escort(0);
    for (const auto id : kUnitIDList) {
        auto * pkUnit = kUnits.Find(id);
        if (!pkUnit) continue;
        const T moves = (pkUnit->*query)(args...);
        if (moves < minimum) minimum = moves;
        if (pkUnit->GetMovementModifiers().HasEscortMobility() && moves > escort) escort = moves;
    }
    return minimum > escort ? minimum : escort;
}

// Linux XP2 RVA 0x293b6f0
Instance::Instance()
    : m_syncArchive(*this, AutoVariableString("Formation"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, GameCore::INVALID_ID, false),
      m_kLocation(AutoVariableString("m_kLocation"), m_syncArchive),
      m_eOwner(AutoVariableString("m_eOwner"), m_syncArchive),
      m_xMovesRemaining(AutoVariableString("m_xMovesRemaining"), m_syncArchive),
      m_eDomain(AutoVariableString("m_eDomain"), m_syncArchive),
      m_bIsEmbarked(AutoVariableString("m_bIsEmbarked"), m_syncArchive, false, false),
      m_bCanEmbark(AutoVariableString("m_bCanEmbark"), m_syncArchive, false, false),
      m_bCanAttack(AutoVariableString("m_bCanAttack"), m_syncArchive, false, false),
      m_bIsRangedCombat(AutoVariableString("m_bIsRangedCombat"), m_syncArchive),
      m_bCanCapture(AutoVariableString("m_bCanCapture"), m_syncArchive),
      m_bHasMoved(AutoVariableString("m_bHasMoved"), m_syncArchive),
      m_bHasMovedIntoZOC(AutoVariableString("m_bHasMovedIntoZOC"), m_syncArchive, false, true),
      m_bIgnoresZOC(AutoVariableString("m_bIgnoresZOC"), m_syncArchive, false, true),
      m_bEvaluatingOperation(AutoVariableString("m_bEvaluatingOperation"), m_syncArchive, false, true),
      m_kLastPath(AutoVariableString("m_kLastPath"), m_syncArchive, true),
      m_kLastPathCacheLocation(AutoVariableString("m_kLastPathCacheLocation"), m_syncArchive),
      m_kUnitIDList(AutoVariableString("m_kUnitIDList"), m_syncArchive) {
    m_syncArchive.getHeader().SetPriority(0);
}

// Linux XP2 RVA 0x293bdf0
Instance::~Instance() {
    auto it = m_kUnitIDList.edit().begin();
    const auto end = m_kUnitIDList.edit().end();
    while (it != end) {
        auto* pkUnit = m_pPlayer->GetUnits().Find(*it);
        if (pkUnit) pkUnit->SetFormation(nullptr);
        ++it;
    }
}

// Linux XP2 RVA 0x293c040
void Instance::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    m_kLocation.edit().SetInvalid();
    m_kUnitIDList.edit().clear();
    m_bIsEmbarked = false;
    m_bCanEmbark = false;
    m_bCanAttack = false;
    m_bHasMoved = false;
    m_bHasMovedIntoZOC = false;
    m_bEvaluatingOperation = false;
    m_eOwner = m_pPlayer->GetID();
    m_xMovesRemaining = GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x293c150
bool Instance::CanAddUnit(GameCore::IDType iUnitID) const {
    return CanAddUnit(m_pPlayer->GetUnits().Find(iUnitID));
}

// Linux XP2 RVA 0x293c180
bool Instance::CanAddUnit(const GameCore::Unit::Instance * pNewUnit) const {
    if (!pNewUnit) return false;
    const auto & kUnitIDList = m_kUnitIDList.get();
    if (!kUnitIDList.size()) return true;

    auto it = kUnitIDList.begin();
    auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
    if (pNewUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR || pNewUnit->IsDelayedDeath() || pNewUnit->IsDead() ) return false;
    if (pNewUnit->GetLocation() != pCurrentUnit->GetLocation()) return false;
    if (pNewUnit->GetDefinition()->IsMakeTradeRoute()) return false;
    if (pNewUnit->GetDefinition()->IsSpy()) return false;

    auto eCurrentUnitFormationClass = pCurrentUnit->GetFormationClass();
    auto eNewUnitFormationClass = pNewUnit->GetFormationClass();
    bool bNewUnitIsSupport = eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_SUPPORT;
    bool bNewUnitIsCivilian = eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_CIVILIAN;
    if (kUnitIDList.size() == 1 &&
        ((bNewUnitIsCivilian && eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_SUPPORT) ||
         (bNewUnitIsSupport && eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_CIVILIAN)))
        return false;

    GameCore::Unit::ConstInstanceArray kOtherFormationUnits;
    const auto * pkCurrentFormation = pNewUnit->GetFormation();
    if (pkCurrentFormation) {
        pkCurrentFormation->GetUnits(&kOtherFormationUnits);
        for (; it != kUnitIDList.end(); ++it) {
            if (*it == pNewUnit->GetID()) return false;
            pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
            eCurrentUnitFormationClass = pCurrentUnit->GetFormationClass();
            if (kOtherFormationUnits.size() > 0) {
                for (const auto* const pkOtherUnit : kOtherFormationUnits) {
                    eNewUnitFormationClass = pkOtherUnit->GetFormationClass();
                    if (eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_AIR ||
                        eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_AIR ||
                        eNewUnitFormationClass == eCurrentUnitFormationClass) return false;
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x293c3b0
uint Instance::GetUnits(GameCore::Unit::ConstInstanceArray * pkDest) const {
    pkDest->clear();
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkDest->push_back(pkUnit);
    }
    return pkDest->size();
}

// Linux XP2 RVA 0x293c450
void Instance::AddUnit(GameCore::IDType iUnitID) {
    if (!CanAddUnit(iUnitID)) return;
    m_kUnitIDList.edit().push_back(iUnitID);
    auto * pJoinUnit = m_pPlayer->GetUnits().Find(iUnitID);
    if (!pJoinUnit) return;
    if (auto * pPrevFormation = pJoinUnit->EditFormation()) {
        pPrevFormation->RemoveUnit(pJoinUnit->GetID());
        if (!pPrevFormation->GetUnitCount()) m_pPlayer->EditFormations().Destroy(pPrevFormation);
    }
    pJoinUnit->SetFormation(this);
    UpdateAttributes();
    const uint nUnitCount = GetUnitCount();
    if (nUnitCount <= 1) return;
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto & formationChangedEvent = pGame->GetSignals().OnUnitFormationChanged;
    formationChangedEvent.Dispatch(pJoinUnit);
    const auto * pUnit = nUnitCount == 2 ? m_pPlayer->GetUnits().Find(GetUnitID(0)) : nullptr;
    GameCore::Reporting::Event::Send(0x7222312b, pJoinUnit->GetComponentID(),
        pUnit ? pUnit->GetComponentID() : GameCore::Player::UnitID());
}

// Linux XP2 RVA 0x293c5c0
void Instance::RemoveUnit(GameCore::IDType iUnitID) {
    auto iter = m_kUnitIDList.edit().begin();
    const auto end = m_kUnitIDList.edit().end();
    UnitIDList formationUnitList;
    for (; iter != end; ++iter) {
        formationUnitList.push_back(*iter);
        if (*iter != iUnitID) continue;
        auto * pUnit = m_pPlayer->GetUnits().Find(iUnitID);
        if (pUnit) pUnit->SetFormation(nullptr);
        m_kUnitIDList.edit().erase(iter);
        UpdateAttributes();
        const uint nUnitCount = GetUnitCount();
        if (pUnit && nUnitCount) {
            auto* game = GameCore::Context::Globals::GetGame();
            auto& changed = game->GetSignals().OnUnitFormationChanged;
            changed.Dispatch(pUnit);
            auto* other = nUnitCount == 1 ? m_pPlayer->GetUnits().Find(GetUnitID(0)) : nullptr;
            GameCore::Reporting::Event::Send(0x45b4e4f8,
                pUnit->GetComponentID(), other ? other->GetComponentID() : GameCore::Player::UnitID());
        }
    }
    for (uint i = 0; i < formationUnitList.size(); ++i) {
        auto * pUnit = m_pPlayer->GetUnits().Find(formationUnitList[i]);
        if (pUnit && pUnit->GetFormation())
            GameCore::Reporting::Event::Send(0xcc1b6864, pUnit->GetComponentID());
    }
}

// Linux XP2 RVA 0x293c830
void Instance::UpdateAttributes() {
    m_bIsEmbarked = false;
    m_bCanEmbark = false;
    m_bCanAttack = false;
    m_bIsRangedCombat = false;
    m_bCanCapture = false;
    m_bIgnoresZOC = false;
    m_eDomain = GameCore::DomainTypes::NO_DOMAIN;
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = m_pPlayer->GetUnits().Find(*it);
        m_bIsEmbarked.edit() |= pkUnit->IsEmbarked();
        m_bCanEmbark.edit() |= pkUnit->CanEmbark();
        m_bCanAttack.edit() |= pkUnit->CanAttack();
        m_bIgnoresZOC.edit() |= pkUnit->IgnoresZOC();
        m_bIsRangedCombat.edit() |= pkUnit->GetRangedCombat() > pkUnit->GetCombat(false) ||
            pkUnit->GetBombardCombat() > pkUnit->GetCombat(false);
        m_bHasMoved.edit() |= pkUnit->HasMoved();
        auto unitDefinition = unitDefinitions.At(static_cast<uint32_t>(pkUnit->GetType()));
        if (unitDefinition) m_bCanCapture.edit() |= unitDefinition->IsCanCapture();
        else m_bCanCapture.edit() = false;
        if (pkUnit->IsEmbarked()) m_eDomain = GameCore::DomainTypes::DOMAIN_SEA;
        else
            m_eDomain = m_eDomain == GameCore::DomainTypes::NO_DOMAIN ? pkUnit->GetDomain() :
                (m_eDomain.get() < pkUnit->GetDomain() ? m_eDomain.get() : pkUnit->GetDomain());
    }

    const auto xMovesRemaining = GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(),
        &GameCore::Unit::Instance::GetMovementMovesRemaining);
    if (m_xMovesRemaining != xMovesRemaining) {
        m_xMovesRemaining = xMovesRemaining;
        for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
            const auto * pkUnit = m_pPlayer->GetUnits().Find(*it);
            GameCore::Reporting::Event::Send(0xc50d66d6,
                pkUnit->GetComponentID(), m_xMovesRemaining.get());
        }
    }
}

// Linux XP2 RVA 0x293cbd0
uint Instance::GetUnits(GameCore::Unit::InstanceArray * pkDest) const {
    pkDest->clear();
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkDest->push_back(pkUnit);
    }
    return pkDest->size();
}

// Linux XP2 RVA 0x293ccf0
GameCore::Unit::Instance * Instance::EditCombatUnit() {
    GameCore::Unit::Instance* pkUnit = nullptr;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    UnitIDList & kUnitList = m_kUnitIDList.edit();
    for (auto it = kUnitList.begin(); it != kUnitList.end(); ++it) {
        pkUnit = kUnits.Find(*it);
        if (pkUnit->IsCombat()) break;
    }
    return pkUnit;
}

// Linux XP2 RVA 0x293cd80
bool Instance::IncludesUnitOfDomain(GameCore::DomainTypes eDomain) const {
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
        if (pCurrentUnit->GetDomain() == eDomain) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293ce00
bool Instance::IncludesUnitOfClass(GameCore::FormationClassTypes eFormation) const {
    for (const auto it : m_kUnitIDList.get()) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(it);
        if (pCurrentUnit->GetFormationClass() == eFormation) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293cef0
void Instance::SetHasMovedIntoZOC(bool bHasMoved) {
    m_bHasMovedIntoZOC = bHasMoved;
    GameCore::Reporting::Event::Send(0xc52231ab, GetComponentID(),
        m_bHasMovedIntoZOC.get());
}

// Linux XP2 RVA 0x293cf50
void Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = GameCore::FixedPoint(0) > m_xMovesRemaining.get() + xDelta
        ? GameCore::FixedPoint(0) : m_xMovesRemaining.get() + xDelta;
    const bool bChanged = xNewMovesRemaining != m_xMovesRemaining.get();
    m_xMovesRemaining = xNewMovesRemaining;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        pkUnit->SetEligibleToHeal(pkUnit->GetHealthModifiers().CanHealAfterAction());
        if (!pkUnit->ChangeMovesRemaining(xDelta) && bChanged)
            GameCore::Reporting::Event::Send(0x3d75b3ed,
                                            GetComponentID(), m_xMovesRemaining.get());
    }
    UpdateAttributes();
}

// Linux XP2 RVA 0x293d100
bool Instance::CanMove() const { return m_xMovesRemaining.get() > GameCore::FixedPoint(0); }

// Linux XP2 RVA 0x293d130
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    return GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(),
        &GameCore::Unit::Instance::GetBaseMoves, GameCore::DomainTypes::NO_DOMAIN);
}

// Linux XP2 RVA 0x293d160
int Instance::GetMaxMoves() const {
    return GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(), &GameCore::Unit::Instance::GetMaxMoves);
}

// Linux XP2 RVA 0x293d190
void Instance::RestoreMovement() {
    const int iFormationMaxMoves = GetMaxMoves();
    const bool bMovementPointsChange = m_xMovesRemaining != GameCore::FixedPoint(iFormationMaxMoves);
    if (m_xMovesRemaining.get().AsInt() != iFormationMaxMoves) m_xMovesRemaining = GameCore::FixedPoint(iFormationMaxMoves);
    SetHasMoved(false);
    const bool bZOCChanged = m_bHasMovedIntoZOC.get();
    m_bHasMovedIntoZOC = false;
    UpdateAttributes();
    if (bMovementPointsChange)
        GameCore::Reporting::Event::Send(0x3d75b3ed, GetComponentID(),
            m_xMovesRemaining.get());
    if (bZOCChanged)
        GameCore::Reporting::Event::Send(0xc52231ab, GetComponentID(),
            m_bHasMovedIntoZOC.get());
}

// Linux XP2 RVA 0x293d2c0
void Instance::SetHasMoved(bool bState) {
    m_bHasMoved = bState;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkUnit->SetNeedsAttention(false);
    }
}

// Linux XP2 RVA 0x293d350
void Instance::FinishMoves() {
    m_xMovesRemaining = GameCore::FixedPoint(0);
    m_bHasMoved = true;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkUnit->FinishMoves();
    }
    UpdateAttributes();
}

// Linux XP2 RVA 0x293d400
void Instance::SyncMovesRemaining() { UpdateAttributes(); }

// Linux XP2 RVA 0x293d410
void Instance::UpdateTechUnlocks() { UpdateAttributes(); }

// Linux XP2 RVA 0x293d4d0
bool Instance::GetIgnoreCost(GameCore::TerrainTypes eTerrainType) const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreTerrain(eTerrainType)) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}

// Linux XP2 RVA 0x293d590
bool Instance::GetIgnoreCost(GameCore::FeatureTypes eFeatureType) const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreFeature(eFeatureType)) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}

// Linux XP2 RVA 0x293d6d0
bool Instance::GetIgnoreShores() const {
    bool ignoreShores = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreShores()) ignoreShores = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreShores;
}

// Linux XP2 RVA 0x293d780
bool Instance::GetIgnoreCliffs() const {
    bool ignoreCliffs = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreCliffs()) ignoreCliffs = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCliffs;
}

// Linux XP2 RVA 0x293d830
bool Instance::GetIgnoreRivers() const {
    bool ignoreRivers = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreRivers()) ignoreRivers = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreRivers;
}

// Linux XP2 RVA 0x293d8e0
void Instance::ClearPathCache() {
    m_kLastPath.edit().clear();
    m_kLastPathCacheLocation.edit().SetInvalid();
}

// Linux XP2 RVA 0x293d910
const GameCore::Map::Plot::Instance * Instance::GetPathFirstPlot() const {
    const uint uiPathSize = m_kLastPath.get().size();
    if (uiPathSize) {
        const auto & kNode = uiPathSize == 1 ? m_kLastPath.get().front() : m_kLastPath.get()[uiPathSize - 2];
        return GameCore::Context::Globals::GetMap()->GetPlotCheckInvalid(kNode.m_iX, kNode.m_iY);
    }
    return nullptr;
}

// Linux XP2 RVA 0x293d9c0
const GameCore::Formation::PathNode * Instance::GetPathFirstNode() const {
    const uint uiPathSize = m_kLastPath.get().size();
    if (uiPathSize) {
        if (uiPathSize == 1) return static_cast<const PathNode *>(&m_kLastPath.get().front());
        return static_cast<const PathNode *>(&m_kLastPath.get()[uiPathSize - 2]);
    }
    return nullptr;
}

// Linux XP2 RVA 0x293da40
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_pPlayer = &GameCore::Context::Globals::GetPlayer(GetOwner());
    for (auto iter = m_kUnitIDList.get().begin(); iter != m_kUnitIDList.get().end(); ++iter) {
        auto * pkUnit = m_pPlayer->GetUnits().Find(*iter);
        if (pkUnit) pkUnit->SetFormation(this);
    }
}

// Linux XP2 RVA 0x293daf0
uint Instance::GetLocationLayer() const {
    GameCore::PlotCoord kLocation = GetLocation();
    if (!kLocation.IsValid()) return -1;
    const auto & kUnitIDList = m_kUnitIDList.get();
    if (kUnitIDList.size() <= 0) return -1;
    const GameCore::Map::UnitContainer & kMapUnits = GameCore::Map::GetInstance().GetUnits();
    const GameCore::Player::UnitID kUnitID(GetOwner(), m_kUnitIDList.get().at(0));
    return kMapUnits.GetUnitLayerID(kUnitID, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x293dba0
GameCore::ReligionTypes Instance::GetReligionType() const {
    for (auto itr = m_kUnitIDList.get().begin(); itr != m_kUnitIDList.get().end(); ++itr) {
        const auto * pkUnit = m_pPlayer->GetUnits().Find(*itr);
        if (pkUnit) return pkUnit->GetReligion().GetReligionType();
    }
    return GameCore::ReligionTypes(-1);
}

} // namespace GameCore::Formation

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x293cc70
const GameCore::Unit::Instance * Instance::GetCombatUnit() const {
    const GameCore::Unit::Instance* pkUnit = nullptr;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        pkUnit = kUnits.Find(*it);
        if (pkUnit->IsCombat()) break;
    }
    return pkUnit;
}

} // namespace GameCore::Formation

// Linux XP2 RVA 0x293ce70
bool GameCore::Formation::Instance::IncludesRangedCombatUnits() const { return m_bIsRangedCombat.get(); }

namespace GameCore::Formation {

// Linux XP2 RVA 0x293ce80
bool Instance::IncludesReligiousCombatUnits() const {
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit && pkUnit->GetReligion().GetReligiousStrength() > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293d650
int Instance::GetBarbarianTribeIndex() const {
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
        if (pCurrentUnit->IsBarbarian()) return pCurrentUnit->GetBarbarianTribeIndex();
    }
    return -1;
}

// Linux XP2 RVA 0x293d970
const GameCore::Map::Plot::Instance * Instance::GetPathLastPlot() const {
    if (!m_kLastPath.get().size()) return nullptr;
    const auto & kNode = m_kLastPath.get().front();
    return GameCore::Context::Globals::GetMap()->GetPlotCheckInvalid(kNode.m_iX, kNode.m_iY);
}

// Linux XP2 RVA 0x293da00
const GameCore::Formation::PathNode * Instance::GetPathLastNode() const {
    if (!m_kLastPath.get().size()) return nullptr;
    return static_cast<const PathNode *>(&m_kLastPath.get().front());
}

} // namespace GameCore::Formation
