#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x29a7ff0
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Instance& value) {
    stream << CurrentVersion;
    stream << value.iTurnsRemaining;
    stream << value.bPreventWork;
    return stream;
}

// Linux XP2 RVA 0x29a8070
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::NuclearReactors& value) {
    stream << CurrentVersion;
    stream << value.iPlotIndex;
    stream << value.eBuildingOwner;
    stream << value.iBuildingAge;
    stream << value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29a80d0
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::NuclearReactors& value) {
    int version;
    stream >> version;
    stream >> value.iPlotIndex;
    stream >> value.eBuildingOwner;
    stream >> value.iBuildingAge;
    stream >> value.iLastAccidentTurn;
    return stream;
}

// Linux XP2 RVA 0x29a8030
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::Instance& value) {
    int version;
    stream >> version;
    stream >> value.iTurnsRemaining;
    if (version >= 2) stream >> value.bPreventWork;
    return stream;
}

// Linux XP2 RVA 0x29a8130
OStream& operator<<(OStream& stream, const GameCore::Game::Fallout::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_Plots;
    stream << value.m_aNuclearReactors;
    stream << value.m_damageOverride;
    return stream;
}

// Linux XP2 RVA 0x29a8190
IStream& operator>>(IStream& stream, GameCore::Game::Fallout::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_Plots;
    if (version >= 3) stream >> value.m_aNuclearReactors;
    ReadVersioned(stream, value.m_damageOverride, version, 4,
                  GameCore::FalloutDamages::USE_FALLOUT_DEFAULT);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include <algorithm>

#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/Platform/Functions.hpp"

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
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
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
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

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x29a8530
void Manager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    auto& signals = static_cast<Game::Instance*>(parent)->GetSignals();
    m_kMapInitializedSignal = signals.OnMapInitialized.Subscribe(
        Message::Slot(this, &Manager::OnMapInitialized));
}

// Linux XP2 RVA 0x29a85d0
void Manager::OnMapInitialized(Map::Instance* pkMap) {
    m_Plots.edit().clear();
    m_Plots.edit().resize(pkMap->GetPlotCount());
}

// Linux XP2 RVA 0x29a8620
void Manager::Uninitialize() {
    m_Plots.edit().clear();
    m_kMapInitializedSignal.Unsubscribe();
}

// Linux XP2 RVA 0x29a8660
Manager& Manager::GetInstance() {
    return Edit();
}

// Linux XP2 RVA 0x29a8650
void Manager::Reset() {
    m_aNuclearReactors.clear();
}

// Linux XP2 RVA 0x29a89f0
void Manager::RemoveFallout(int plot) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    const auto* map = Context::Globals::GetMap();
    m_Plots.edit()[plot].iTurnsRemaining = 0;
    const int preventWork = m_Plots.get()[plot].bPreventWork;
    const PlotCoord location = map->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, 0, preventWork);
    Reporting::Event::Send(0x8e5e1e95u, location, 0, preventWork);
}

// Linux XP2 RVA 0x29a8ac0
int Manager::GetFalloutTurnsRemaining(int iPlotID) const {
    if (iPlotID < 0 || iPlotID >= static_cast<int>(m_Plots.get().size())) return -1;
    return m_Plots.get()[iPlotID].iTurnsRemaining;
}

// Linux XP2 RVA 0x29a8c00
bool Manager::GetFalloutPreventsWork(int iPlotID) const {
    if (iPlotID < 0 || iPlotID >= static_cast<int>(m_Plots.get().size())) return false;
    const GameCore::Game::Fallout::Instance kPlotFallout = m_Plots.get()[iPlotID];
    return kPlotFallout.iTurnsRemaining > 0 && kPlotFallout.bPreventWork;
}

// Linux XP2 RVA 0x29a8d40
bool Manager::HasFallout(int iPlotID) const {
    if (iPlotID >= 0 && iPlotID < static_cast<int>(m_Plots.get().size())) {
        if (m_Plots.get()[iPlotID].iTurnsRemaining > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29a8d80
bool Manager::HasFallout(const PlotCoord& location) const {
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    return plot && HasFallout(plot->GetIndex());
}

// Linux XP2 RVA 0x29a8dd0
int Manager::GetFalloutDamage() const {
    if (m_damageOverride != -1) return m_damageOverride.get();
    return Context::Globals::GetParameters()->PLOT_CONTAMINATION_DAMAGE_BASE();
}

// Linux XP2 RVA 0x29a8e10
void Manager::AddNuclearReactor(int iPlotIndex, PlayerTypes eOwner) {
    if (iPlotIndex < 0 || eOwner == PlayerTypes::NO_PLAYER) return;
    NuclearReactors reactor;
    reactor.iPlotIndex = iPlotIndex;
    reactor.eBuildingOwner = eOwner;
    reactor.iBuildingAge = 0;
    reactor.iLastAccidentTurn = -1;
    m_aNuclearReactors.push_back(reactor);
}

// Linux XP2 RVA 0x29a8e70
void Manager::RemoveNuclearReactor(int plot) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex == plot) {
            m_aNuclearReactors.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x29a9110
int Manager::GetReactorAge(const City::Instance* city) const {
    if (!city) return 0;
    const auto& buildings = city->GetBuildings();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        const auto* xp2 = Definitions::GetBuilding_XP2Definitions().Find((*it)->GetTypeHash());
        if (!xp2 || !xp2->IsNuclearReactor()) continue;
        const int plot = buildings.GetBuildingLocation(static_cast<BuildingTypes>((*it)->GetCollectionIndex()));
        if (plot >= 0) return GetReactorAge(plot);
    }
    return 0;
}

// Linux XP2 RVA 0x29aa4e0
const NuclearReactors* Manager::GetReactorByIndex(int index) const {
    return static_cast<unsigned>(index) < m_aNuclearReactors.size() ? &m_aNuclearReactors[index] : nullptr;
}

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29a8670
void Manager::DoTurn() {
    UpdateFallout();
    UpdateNuclearReactorStatus();
}

// Linux XP2 RVA 0x29a82d0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_FalloutManager.cpp"),
        135, 51, 0) Manager();
}

// Linux XP2 RVA 0x29a8340
Manager::Manager()
    : m_syncArchive(*this, "Game_FalloutManager", AutoVariable::GetSyncManager()),
      m_Plots("m_Plots", m_syncArchive),
      m_damageOverride("m_damageOverride", m_syncArchive, -1, false) {}

// Linux XP2 RVA 0x29a8210
const GameCore::Game::Fallout::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29a8230
GameCore::Game::Fallout::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29a8250
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29a8690
void Manager::UpdateFallout() {
    const auto* map = Context::Globals::GetMap();
    const int count = static_cast<int>(m_Plots.get().size());
    for (int i = 0; i < count; ++i) {
        if (m_Plots.get()[i].iTurnsRemaining <= 0) continue;
        const int turns = --m_Plots.edit()[i].iTurnsRemaining;
        const int prevent = m_Plots.get()[i].bPreventWork;
        const auto location = map->GetPlotXY(i);
        Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
        Reporting::Event::Send(0x8e5e1e95u, location, turns, prevent);
        const auto& visibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
        const auto state = visibility.GetRevealedState(map->GetPlotXY(i));
        Reporting::Event::Send(0x8cbda9f3u, map->GetPlotXY(i),
            state == RevealedState::VISIBLE ? 2 : 0);
    }
}

// Linux XP2 RVA 0x29a8870
bool Manager::AddFallout(int plot, int turns) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return false;
    const auto* tile = Context::Globals::GetMap()->GetPlot(plot);
    if (!tile) return false;
    const int previous = m_Plots.get()[plot].iTurnsRemaining;
    if (previous > turns) turns = previous;
    m_Plots.edit()[plot].iTurnsRemaining = turns;
    const int prevent = m_Plots.get()[plot].bPreventWork;
    const auto location = tile->GetLocation();
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(0x8e5e1e95u, location, turns, prevent);
    const auto& visibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
    const auto state = visibility.GetRevealedState(tile->GetIndex());
    if (state == RevealedState::VISIBLE)
        Reporting::Event::Send(0x8cbda9f3u, tile->GetLocation(), static_cast<int>(state));
    return true;
}

// Linux XP2 RVA 0x29a8b00
void Manager::SetFalloutTurnsRemaining(int plot, int turns) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    if (turns <= 0) return RemoveFallout(plot);
    m_Plots.edit()[plot].iTurnsRemaining = turns;
    const int prevent = m_Plots.get()[plot].bPreventWork;
    const auto location = Context::Globals::GetMap()->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(0x8e5e1e95u, location, turns, prevent);
}

// Linux XP2 RVA 0x29a8c40
void Manager::SetFalloutPreventsWork(int plot, bool prevent) {
    if (plot < 0 || plot >= static_cast<int>(m_Plots.get().size())) return;
    if (m_Plots.get()[plot].bPreventWork == prevent) return;
    m_Plots.edit()[plot].bPreventWork = prevent;
    const int turns = m_Plots.get()[plot].iTurnsRemaining;
    const auto location = Context::Globals::GetMap()->GetPlotXY(plot);
    Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
    Reporting::Event::Send(0x8e5e1e95u, location, turns, prevent);
}

// Linux XP2 RVA 0x29a8f30
void Manager::ResetReactorAge(int plot) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex != plot) continue;
        it->iBuildingAge = 0;
        if (const auto* tile = Context::Globals::GetMap()->GetPlot(plot)) {
            for (const auto* xp2 : Definitions::GetBuilding_XP2Definitions()) {
                if (!xp2->IsNuclearReactor()) continue;
                const auto* building = Definitions::GetBuildingDefinitions().Find(xp2->GetBuildingTypeHash());
                if (!building) continue;
                const auto type = static_cast<BuildingTypes>(building->GetCollectionIndex());
                if (type != BuildingTypes::NO_BUILDING && tile->GetDistrictType() != DistrictTypes::NO_DISTRICT &&
                    !tile->IsCity()) {
                    if (auto* city = City::CManager::EditCity(tile->GetCityAttributes().GetOwningCity()))
                        city->EditBuildings().SetPillaged(type, false, false, PlayerTypes::NO_PLAYER);
                }
                break;
            }
        }
        Reporting::Event::Send(0x686fdce3u, plot);
        return;
    }
}

// Linux XP2 RVA 0x29a91c0
int Manager::PopulatePossibleNuclearAccidents(RealismSettingTypes eRealism, RandomEventTypes eEvent,
                                               PossibleEventList* pkEventList,
                                               Utilities::WeightedVector<int, 1>* pkWeightedList) {
    int iWeightAllocated = 0;
    const int iGameTurn = Game::GetInstance().GetCurrentGameTurn();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (!pkEvent || pkEvent->GetEffectOperatorTypeHash() != 0x3965526fu) return iWeightAllocated;

    const auto& kFrequencies = pkEvent->GetFrequencyCollection();
    const auto& pRealismSettings = Definitions::GetRealismSettingDefinitions();
    float fFrequency = 1.0f;
    for (const auto* const& frequency : kFrequencies) {
        const auto* pSetting = pRealismSettings.Find(frequency->GetRealismSettingTypeHash());
        if (pSetting && pSetting->GetCollectionIndex() == static_cast<int>(eRealism)) {
            fFrequency = frequency->GetOccurrencesPerGame();
            break;
        }
    }

    const auto& buildings = Definitions::GetBuilding_XP2Definitions();
    BuildingTypes eReactor = BuildingTypes::NO_BUILDING;
    for (auto* buildingInfo : buildings) {
        if (!buildingInfo->IsNuclearReactor()) continue;
        const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().Find(buildingInfo->GetBuildingTypeHash());
        if (pBuildingInfo) {
            eReactor = static_cast<BuildingTypes>(pBuildingInfo->GetCollectionIndex());
            break;
        }
    }
    if (eReactor == BuildingTypes::NO_BUILDING) return iWeightAllocated;
    const int iSeverity = pkEvent->GetSeverity();
    for (auto* it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        const auto* pkPlot = Context::Globals::GetMap()->GetPlot(it->iPlotIndex);
        const City::Instance* city = nullptr;
        if (pkPlot) {
            const auto owningCityId = pkPlot->GetCityAttributes().GetOwningCity();
            city = City::CManager::GetCity(owningCityId);
        }
        bool bIsPillaged = false;
        if (city) bIsPillaged = city->GetBuildings().IsPillaged(eReactor);
        const int iReactorAge = it->iBuildingAge;
        const int iBaseTurnRisk = pkEvent->GetMinTurnAtRisk();
        auto& economic = Rules::Economic::Get();
        const int iMinTurnRisk = economic.AdjustForGameSpeed(iBaseTurnRisk);
        if (bIsPillaged || iReactorAge < iMinTurnRisk) continue;

        PossibleEvent kNewEvent;
        kNewEvent.m_eRandomEvent = eEvent;
        kNewEvent.m_eSeverity = static_cast<RandomEventSeverityTypes>(iSeverity);
        kNewEvent.m_iLocationPlotIndex = it->iPlotIndex;
        pkEventList->push_back(kNewEvent);
        const float fWeight = iReactorAge * fFrequency - iMinTurnRisk;
        PossibleEvent* pkMostRecentEvent = &pkEventList->back();
        (void)pkMostRecentEvent;
        pkWeightedList->push_back(static_cast<int>(pkEventList->size()) - 1, static_cast<int>(fWeight));
        iWeightAllocated += static_cast<int>(fWeight);
    }
    (void)iGameTurn;
    return iWeightAllocated;
}

// Linux XP2 RVA 0x29a94b0
FixedPoint Manager::GetChanceOfNuclearAccident(const City::Instance* city, int minimumSeverity) const {
    const int reactorAge = GetReactorAge(city);
    FixedPoint baseChancePerTurn(0);
    const int numGameTurns = Game::GetInstance().GetGameEndTurn();
    const auto gameRealism = Context::Globals::GetConfiguration()->GetRealism();
    const uint realismHash = Definitions::GetRealismSettingDefinitions()
        .At(static_cast<unsigned>(gameRealism))->GetRealismSettingTypeHash();
    if (reactorAge > 0) {
        const auto& randomEvents = Definitions::GetRandomEventDefinitions();
        for (auto* const& randomEvent : randomEvents) {
            if (randomEvent->GetEffectOperatorTypeHash() == 0x3965526fu &&
                randomEvent->GetSeverity() >= minimumSeverity && reactorAge > randomEvent->GetMinTurnAtRisk()) {
                for (auto* const& frequency : randomEvent->GetFrequencyCollection()) {
                    if (frequency->GetRealismSettingTypeHash() == realismHash) {
                        baseChancePerTurn = std::max(baseChancePerTurn,
                            Rules::Economic::Get().AdjustForGameSpeedInverted(FixedPoint(1)) *
                            FixedPoint(reactorAge - randomEvent->GetMinTurnAtRisk()) *
                            FixedPoint(frequency->GetOccurrencesPerGame()));
                        break;
                    }
                }
            }
        }
    }
    (void)numGameTurns;
    return baseChancePerTurn;
}

// Linux XP2 RVA 0x29a9690
void Manager::TriggerNuclearAccident(PossibleEvent& kEvent, HistoricalEvent& kThisTurnEvent) {
    const int iLocationPlotIndex = kEvent.m_iLocationPlotIndex;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iLocationPlotIndex);
    if (!pkPlot) return;
    const PlotCoord& kLocation = pkPlot->GetLocation();
    if (!kLocation.IsValid()) return;
    const int gameTurn = Game::GetInstance().GetCurrentGameTurn();
    SetReactorAccidentTurn(iLocationPlotIndex, gameTurn);

    auto& kRandEvts = RandomEvents::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const RandomEventTypes eEvent = kEvent.m_eRandomEvent;
    const auto* pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (!pEvent) return;

    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iUnitsLost = 0;

    PlayerRandomDamageArray allDamageDealt;
    const auto& pEventDamages = pEvent->GetDamageCollection();
    for (const auto* kDamage : pEventDamages) {
        const auto* pkMap = Context::Globals::GetMap();
        const int iPercentChance = kDamage->GetPercentage();
        BuildingTypes eReactor = BuildingTypes::NO_BUILDING;
        const auto& buildings = Definitions::GetBuilding_XP2Definitions();
        for (auto* buildingInfo : buildings) {
            if (!buildingInfo->IsNuclearReactor()) continue;
            const auto* pBuildingInfo = Definitions::GetBuildingDefinitions().Find(buildingInfo->GetBuildingTypeHash());
            if (!pBuildingInfo) continue;
            eReactor = static_cast<BuildingTypes>(pBuildingInfo->GetCollectionIndex());
            break;
        }
        if (eReactor != BuildingTypes::NO_BUILDING &&
            pkPlot->GetDistrictType() != DistrictTypes::NO_DISTRICT && !pkPlot->IsCity()) {
            if (auto* city = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity()))
                city->EditBuildings().SetPillaged(eReactor, true, false, PlayerTypes::NO_PLAYER);
        }

        const int iDiceRoll = Game::GetInstance().GetRandNum(100, "Pillage Improvement Chance");
        if (iPercentChance > iDiceRoll)
            kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), iLocationPlotIndex, allDamageDealt);

        const int iNumRings = pEvent->GetHexes();
        if (iNumRings <= 0) continue;
        int iNumRing = 0;
        do {
            ++iNumRing;
            pkMap->IterateRing(kLocation, iNumRing,
                [iPercentChance, &kRandEvts, &kDamage, &allDamageDealt](const Map::Plot::Instance* plot) {
                    if (plot->IsImpassable()) return;
                    const int plotIndex = plot->GetIndex();
                    if (Game::GetInstance().GetRandNum(100, "Pillage Improvement Chance") >= iPercentChance) return;
                    kRandEvts.DealEventDamage(kDamage->GetCollectionIndex(), plotIndex, allDamageDealt);
                });
        } while (iNumRing < iNumRings);
    }

    for (PlayerTypes iPlayerID : Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(iPlayerID);
        iPopLost += allDamageDealt.GetKilledPopCount(iPlayerID);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(iPlayerID);
    }

    const Player::CityID owningCityId =
        Context::Globals::GetMap()->GetPlot(kLocation)->GetCityAttributes().GetOwningCity();
    const City::Instance* pkCity = City::CManager::GetCity(owningCityId);
    kThisTurnEvent.m_iStartPlot = Context::Globals::GetMap()->GetPlot(kLocation)->GetIndex();
    kThisTurnEvent.m_iCurrentPlot = kThisTurnEvent.m_iStartPlot;
    kThisTurnEvent.m_eCurrentDirection = static_cast<DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    if (pkCity)
        kThisTurnEvent.m_szName = pkCity->GetName();
    else
        kThisTurnEvent.m_szName = "";

    allDamageDealt.SendSignal(eEvent);
    Reporting::Event::Send(Reporting::Event::Type(0xe869c8ffu, static_cast<uint>(eEvent)),
        Reporting::Value(0x8c468e3cu, kLocation),
        Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()));
    SendNotification(pkCity, kLocation, kEvent.m_eRandomEvent, iTilesDamaged, iPopLost, iUnitsLost);
}

// Linux XP2 RVA 0x29a9cc0
void Manager::SendNotification(const City::Instance* city, const PlotCoord& location, RandomEventTypes event,
                               int tiles, int population, int units) {
    RandomEvents::Get();
    const auto* definition = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned>(event));
    int turn = Game::GetInstance().GetCurrentGameTurn();
    if (!city || !definition) return;
    Localization::String message, summary;
    if (definition->GetSeverity() == 0) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV0_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV0_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), 0x68aaa411u, location, message, summary);
        }
    } else if (definition->GetSeverity() == 1) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV1_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV1_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), 0x1fad9487u, location, message, summary);
        }
    } else if (definition->GetSeverity() == 2) {
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV2_MESSAGE"));
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_NUCLEAR_ACCIDENT_SEV2_SUMMARY"));
        summary << city->GetName();
        summary << tiles;
        summary << population;
        summary << units;
        const auto& players = Player::Manager::GetInstance().GetAliveMajors();
        auto player = players.begin();
        const auto playerEnd = players.end();
        for (; player != playerEnd; ++player) {
            if ((*player)->GetVisibility().IsRevealed(location))
                Reporting::Notification::Send((*player)->GetID(), 0x86a4c53du, location, message, summary);
        }
    }
    if (auto* log = Context::Globals::GetLogging()->GetLogFile(0x139cb572u)) {
        ::String::Basic text;
        text.Reserve(128);
        text.Format("%d, NUCLEAR_ACCIDENT, Severity=%d, %s, Location: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d",
                    turn, definition->GetSeverity(), city->GetName(), location.x, location.y, tiles, population, units);
        log->Message(text.c_str());
    }
}

// Linux XP2 RVA 0x29aa450
void Manager::GetFalloutData(Instance* pkBuffer, uint uiBufferSize) const {
    if (pkBuffer) {
        const uint nPlotCount = static_cast<uint>(m_Plots.get().size());
        for (uint i = 0; i < uiBufferSize && i < nPlotCount; ++i) {
            *pkBuffer++ = m_Plots.get()[i];
        }
    }
}

// Linux XP2 RVA 0x29aa4c0
void Manager::GetReactorData(eastl::vector<NuclearReactors, eastl::allocator>& aData) const {
    aData = m_aNuclearReactors;
}

} // namespace GameCore::Game::Fallout

// Linux XP2 RVA 0x29aa440
bool GameCore::Game::Fallout::Manager::InitializeVisualState(Component::VisualStateSequence sequence) {
    return RestoreVisualState(sequence);
}

// Linux XP2 RVA 0x29aa2c0
bool GameCore::Game::Fallout::Manager::RestoreVisualState(Component::VisualStateSequence sequence) {
    if (sequence != Component::VisualStateSequence::PrePlayer) return true;
    const auto* map = Context::Globals::GetMap();
    const int count = static_cast<int>(m_Plots.get().size());
    for (int i = 0; i < count; ++i) {
        const int turns = m_Plots.get()[i].iTurnsRemaining;
        if (turns <= 0) continue;
        const int prevent = m_Plots.get()[i].bPreventWork;
        const auto location = map->GetPlotXY(i);
        Context::Globals::GetGame()->GetSignals().FalloutChanged.Dispatch(location, turns, prevent);
        Reporting::Event::Send(0x8e5e1e95u, location, turns, prevent);
        const auto& visibility = Map::GetInstance().GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver());
        const auto state = visibility.GetRevealedState(map->GetPlotXY(i));
        if (state == RevealedState::VISIBLE)
            Reporting::Event::Send(0x8cbda9f3u, map->GetPlotXY(i), static_cast<int>(state));
    }
    return true;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Fallout {
Manager::~Manager() = default;
}

// Linux XP2 RVA 0x29aa570
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Fallout::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game::Fallout {

// Linux XP2 RVA 0x29a8830
void Manager::UpdateNuclearReactorStatus() {
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        it->iBuildingAge = static_cast<int>(it->iBuildingAge + 1u);
}

// Linux XP2 RVA 0x29a8ed0
bool Manager::HasNuclearReactor(int plot) const {
    if (plot < 0) return false;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it)
        if (it->iPlotIndex == plot) return true;
    return false;
}

// Linux XP2 RVA 0x29a9c20
void Manager::SetReactorAccidentTurn(int plot, int turn) {
    if (plot < 0) return;
    for (auto it = m_aNuclearReactors.begin(); it != m_aNuclearReactors.end(); ++it) {
        if (it->iPlotIndex == plot) {
            it->iLastAccidentTurn = turn;
            return;
        }
    }
}

} // namespace GameCore::Game::Fallout
