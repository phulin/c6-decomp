#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const unsigned int CurrentVersion = 1;

// Linux XP2 RVA 0x29ff7f0
OStream& operator<<(OStream& stream, const GameCore::Game::NameManager& value) {
    stream << CurrentVersion;
    stream << value.m_UsedCityNames;
    return stream;
}

// Linux XP2 RVA 0x29ff830
IStream& operator>>(IStream& stream, GameCore::Game::NameManager& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_UsedCityNames;
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"

#include <algorithm>
#include <utility>
#include <vector>

namespace Collection {

// Linux XP2 RVA 0x2a02200
template<class Iterator>
Iterator UnsortedUnique(Iterator first, Iterator last) {
    // Game_NameManager.cpp sorts the iterators themselves. Equal text in
    // different slots therefore retains both positions in the weighted draw.
    std::vector<Iterator> slots;
    slots.reserve(last - first);
    for (auto it = first; it != last; ++it) slots.push_back(it);
    ASL::StdLib::Sort::sort(slots.begin(), slots.end());
    slots.erase(std::unique(slots.begin(), slots.end()), slots.end());

    auto out = first;
    std::size_t index = 0;
    for (auto it = first; it != last && index != slots.size(); ++it) {
        if (it != slots[index]) continue;
        std::swap(*it, *out);
        ++index;
        ++out;
    }
    return out;
}

} // namespace Collection

namespace String { static bool IsNullOrEmpty(const char * text); }
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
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

#include <algorithm>
#include <tuple>

namespace GameCore::Game {

uint NameManager::ms_uiComponentIndex = ~0u;
uint NameManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ff930
GameCore::Game::NameManager * NameManager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Game_NameManager.cpp"),
                0x59, 0x33, 0) NameManager;
}

// Linux XP2 RVA 0x29ff9a0
NameManager::NameManager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("GameNameManager"), AutoVariable::GetSyncManager()),
      m_bSkipContinentSearches(false),
      m_UsedCityNames(AutoVariableString("m_UsedCityNames"), m_syncArchive),
      m_UnitNameParts() {
    const GameCore::Player::ComponentID componentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_NAMEMANAGER);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x29ff870
const GameCore::Game::NameManager & NameManager::Get() {
    return *static_cast<const NameManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff890
GameCore::Game::NameManager & NameManager::Edit() {
    return *static_cast<NameManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff8b0
void NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29ffca0
void NameManager::Uninitialize() {
    m_UsedCityNames.edit().clear();
    m_UnitNameParts.clear();
    m_bSkipContinentSearches = false;
}

// Linux XP2 RVA 0x29ffad0
void NameManager::Initialize(GameCore::Game::IInstance * parent) {
    m_pkParent = parent;
    GameCore::Context::Instance * context = GameCore::Context::Globals::GetContext();
    Database::IDatabaseConnection1 * db = context->GetGameplayDatabase();
    const char * sqlHasContinents = "SELECT 1 FROM CityNames WHERE ContinentType IS NOT NULL LIMIT 1";
    Database::QueryPtr query(db->Query(sqlHasContinents, -1));
    if (query) {
        m_bSkipContinentSearches = true;
        if (query->Step()) m_bSkipContinentSearches = false;
    }
    m_UsedCityNames.edit().clear();

    if (db) {
        const char * sqlUnitNames = "Select NameType, TextKey from UnitNames order by ID";
        Database::QueryPtr q(db->Query(sqlUnitNames, -1));
        if (q) {
            while (q->Step()) {
                const char * szPart = q->GetText(0);
                const char * szTextKey = q->GetText(1);
                if (szPart && szTextKey) {
                    m_UnitNameParts.push_back(std::tuple<uint, GameCore::LocalizationString>(
                        GameCore::Utilities::MakeHash(szPart), szTextKey));
                }
            }
        }
    }
    using UnitNamePart = std::tuple<uint, GameCore::LocalizationString>;
    ASL::StdLib::Sort::sort(m_UnitNameParts.begin(), m_UnitNameParts.end(),
        [](const UnitNamePart & lhs, const UnitNamePart & rhs) { return std::get<0>(lhs) < std::get<0>(rhs); });
}

// Linux XP2 RVA 0x29ffd10
void NameManager::Reset() {
    GameCore::Game::IInstance * parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x29ffd40
void NameManager::GenerateCityName(const GameCore::Player::Instance & player, bool isCapital,
                                   const GameCore::PlotCoord & location,
                                   GameCore::LocalizationString & name) {
    const GameCore::Configuration::Player::Instance & playerConfig = player.GetConfiguration();
    const char * szCivilization = playerConfig.GetCivilizationTypeName(false);
    const char * szLeader = playerConfig.GetLeaderTypeName(false);
    const char * szContinentType = nullptr;
    const GameCore::Map::Plot::Instance * plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    if (plot) {
        const GameCore::ContinentTypes continent = plot->GetContinentType();
        if (continent != GameCore::ContinentTypes(-1)) {
            const auto * definition = GameCore::Definitions::GetContinentDefinitions().At(
                static_cast<uint32_t>(continent));
            if (definition) szContinentType = definition->GetContinentType();
        }
    }
    int32_t randomDepth = 10;
    const auto * civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
        static_cast<uint32_t>(playerConfig.GetCivilizationTypeID()));
    if (civilization) randomDepth = civilization->GetRandomCityNameDepth();
    if (!GenerateCityName(szCivilization, szLeader, szContinentType, isCapital, randomDepth, name))
        name = "LOC_CITY_NAME_BLANK";
}

// Linux XP2 RVA 0x29ffe40
bool NameManager::GenerateCityName(const char * civilization, const char * leader,
                                   const char * continent, bool isCapital, int32_t randomDepth,
                                   GameCore::LocalizationString & cityName) {
    GameCore::Context::Instance * context = GameCore::Context::Globals::GetContext();
    Database::IDatabaseConnection1 * db = context->GetGameplayDatabase();
    if (FindCapitalCityName(db, isCapital, civilization, leader, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }

    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> possibleNames;
    GetPossibleCityNames(db, civilization, leader, continent, possibleNames);
    RemoveDuplicates(possibleNames);
    RemoveCityNamesInUse(possibleNames);
    if (PickWeightedRandomName(possibleNames, randomDepth, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }
    if (GetFirstUnusedCivilizationCityName(db, continent, cityName)) {
        MarkCityNamedAsUsed(cityName);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x29fff70
bool NameManager::FindCapitalCityName(Database::IDatabaseConnection1 * db, bool isCapital,
                                      const char * civilization, const char * leader,
                                      GameCore::LocalizationString & name) {
    if (isCapital && !String::IsNullOrEmpty(civilization) && !String::IsNullOrEmpty(leader)) {
        GameCore::LocalizationString capital;
        Database::QueryPtr query(db->Query(("SELECT CapitalName from CivilizationLeaders where CivilizationType = ? AND LeaderType = ? LIMIT 1"), -1));
        if (query) {
            query->BindText(1, civilization, -1);
            query->BindText(2, leader, -1);
            if (query->Step()) capital = query->GetText(0);
            query->Reset();
        }
        if (capital.GetLength() == 0) {
            Database::QueryPtr query(db->Query(("SELECT CapitalName from CivilizationLeaders where CivilizationType = ? LIMIT 1"), -1));
            if (query > 0) {
                query->BindText(1, civilization, -1);
                if (query->Step()) capital = query->GetText(0);
                query->Reset();
            }
        }
        if (!CityNameWasUsed(capital)) {
            name = capital;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a00150
void NameManager::MarkCityNamedAsUsed(const GameCore::LocalizationString & cityName) {
    if (CityNameWasUsed(cityName)) return;
    m_UsedCityNames.edit().push_back(cityName);
}

// Linux XP2 RVA 0x2a00190
void NameManager::GetPossibleCityNames(Database::IDatabaseConnection1 * db, const char * civilization,
                                       const char * leader, const char * continent,
                                       ::Types::Vector<GameCore::LocalizationString,
                                                     ::Types::LinearAlloc::Default<1, 0>> & names) {
    const char * sqlFindByCivilization =
        "SELECT CityName from CityNames where CivilizationType = ? and (LeaderType IS NULL OR LeaderType = ?) ORDER BY SortIndex";
    const char * sqlFindByCivilizationAndContinent =
        "SELECT CityName from CityNames where CivilizationType = ? and (LeaderType IS NULL OR LeaderType = ?) and (ContinentType IS NULL OR ContinentType = ?) ORDER BY SortIndex";
    const char * sqlFindByContinent =
        "SELECT CityName from CityNames where CivilizationType IS NULL and LeaderType IS NULL and (ContinentType IS NULL OR ContinentType = ?) ORDER BY SortIndex";

    if (!m_bSkipContinentSearches) {
        Database::QueryPtr qFindByCivilizationAndContinent(db->Query(sqlFindByCivilizationAndContinent, -1));
        if (qFindByCivilizationAndContinent) {
            qFindByCivilizationAndContinent->BindText(1, civilization, -1);
            qFindByCivilizationAndContinent->BindText(2, leader, -1);
            qFindByCivilizationAndContinent->BindText(3, continent, -1);
            while (qFindByCivilizationAndContinent->Step()) {
                const char * szCityName = qFindByCivilizationAndContinent->GetText(0);
                names.push_back(szCityName);
            }
            qFindByCivilizationAndContinent->Reset();
        }

        Database::QueryPtr qFindByContinent(db->Query(sqlFindByContinent, -1));
        if (qFindByContinent) {
            qFindByContinent->BindText(1, continent, -1);
            while (qFindByContinent->Step()) {
                const char * szCityName = qFindByContinent->GetText(0);
                names.push_back(szCityName);
            }
            qFindByContinent->Reset();
        }
    }

    Database::QueryPtr qFindByCivilization(db->Query(sqlFindByCivilization, -1));
    if (qFindByCivilization) {
        qFindByCivilization->BindText(1, civilization, -1);
        qFindByCivilization->BindText(2, leader, -1);
        while (qFindByCivilization->Step()) {
            const char * szCityName = qFindByCivilization->GetText(0);
            names.push_back(szCityName);
        }
        qFindByCivilization->Reset();
    }
}

// Linux XP2 RVA 0x2a00500
bool NameManager::PickWeightedRandomName(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & collection,
    int32_t maxRandomDepth, GameCore::LocalizationString & name) {
    if (maxRandomDepth <= 0) return false;
    const size_t depth = static_cast<size_t>(maxRandomDepth);
    if (collection.size() > depth) collection.resize(depth);
    return PickWeightedRandomName(collection, name);
}

// Linux XP2 RVA 0x2a00570
bool NameManager::GetFirstUnusedCivilizationCityName(Database::IDatabaseConnection1 * db,
                                                      const char * continent,
                                                      GameCore::LocalizationString & name) {
    GameCore::LocalizationString cityName;
    if (!m_bSkipContinentSearches) {
        const char * sqlFindAnyByContinent =
            "SELECT CityName from CityNames where ContinentType = ? ORDER BY SortIndex";
        Database::QueryPtr qFindAnyByContinent(db->Query(sqlFindAnyByContinent, -1));
        if (qFindAnyByContinent) {
            qFindAnyByContinent->BindText(1, continent, -1);
            while (qFindAnyByContinent->Step()) {
                cityName = qFindAnyByContinent->GetText(0);
                if (!CityNameWasUsed(cityName)) {
                    name = cityName;
                    return true;
                }
            }
            qFindAnyByContinent->Reset();
        }
    }

    const char * sqlFindByCivilization =
        "SELECT CityName from CityNames where CivilizationType = ? ORDER By SortIndex";
    Database::QueryPtr qFindByCivilization(db->Query(sqlFindByCivilization, -1));
    if (qFindByCivilization) {
        GameCore::Game::Instance * pGame = static_cast<GameCore::Game::Instance *>(m_pkParent);
        GameCore::Player::Manager & playerManager = pGame->GetPlayerManager();
        const auto & wasEverAliveCivilizations = playerManager.GetWasEverAliveMajors();
        ::Types::Vector<GameCore::CivilizationTypes, ::Types::LinearAlloc::Default<1, 0>> everAliveCivHashes;
        for (GameCore::Player::Instance * const & civ : wasEverAliveCivilizations) {
            const GameCore::CivilizationTypes civHash = civ->GetConfiguration().GetCivilizationTypeID();
            everAliveCivHashes.push_back(civHash);
        }

        const auto & civilizations = GameCore::Definitions::GetCivilizationDefinitions();
        for (const auto& civ : civilizations) {
            const GameCore::CivilizationTypes hash = GameCore::CivilizationTypes(civ->GetTypeHash());
            if (std::find(everAliveCivHashes.begin(), everAliveCivHashes.end(), hash) != everAliveCivHashes.end())
                continue;
            qFindByCivilization->BindText(1, civ->GetCivilizationType(), -1);
            while (qFindByCivilization->Step()) {
                cityName = qFindByCivilization->GetText(0);
                if (!CityNameWasUsed(cityName)) {
                    name = cityName;
                    return true;
                }
            }
            qFindByCivilization->Reset();
        }
    }

    const char * sqlFindAny = "SELECT CityName from CityNames ORDER BY SortIndex";
    Database::QueryPtr qFindAny(db->Query(sqlFindAny, -1));
    if (qFindAny) {
        qFindAny->BindText(1, continent, -1);
        while (qFindAny->Step()) {
            cityName = qFindAny->GetText(0);
            if (!CityNameWasUsed(cityName)) {
                name = cityName;
                return true;
            }
        }
        qFindAny->Reset();
    }
    return false;
}

// Linux XP2 RVA 0x2a00980
bool NameManager::CityNameWasUsed(const GameCore::LocalizationString & cityName) const {
    if (cityName.GetLength() != 0) {
        const auto & collection = m_UsedCityNames.get();
        const auto it = std::find_if(collection.cbegin(), collection.cend(), [&cityName](
            const GameCore::LocalizationString & name) { return name == cityName; });
        return it != collection.cend();
    }
    return false;
}

// Linux XP2 RVA 0x2a00aa0
void NameManager::MarkCityNamedAsUnused(const GameCore::LocalizationString & cityName) {
    if (cityName.GetLength() == 0) return;
    auto & collection = m_UsedCityNames.edit();
    const auto it = std::find_if(collection.begin(), collection.end(), [&cityName](
        const GameCore::LocalizationString & name) { return name == cityName; });
    if (it != collection.end()) collection.erase(it);
}

// Linux XP2 RVA 0x2a00b40
bool NameManager::PickWeightedRandomName(
    const ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & collection,
    GameCore::LocalizationString & name) {
    const unsigned int size = collection.size();
    if (size != 0) {
        GameCore::Random::RandomNumberDelegate rand_function = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(m_pkParent),
            &GameCore::Game::Instance::GetRandNum);
        GameCore::Utilities::WeightedVector<unsigned int, 25> randomPool;
        unsigned int weight = size;
        for (unsigned int index = 0; index < size; ++index) {
            randomPool.push_back(index, static_cast<int>(weight));
            --weight;
        }
        const unsigned int uiChoice = randomPool.ChooseByWeight(&rand_function, "Choosing a City Name");
        name = collection[uiChoice];
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a00c30
bool NameManager::GetUnitNamePart(const GameCore::Unit::Instance & unit, uint part,
                                  GameCore::LocalizationString & out,
                                  GameCore::Random::RandomNumberDelegate rndFcn) {
    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        using UnitNamePart = std::tuple<uint, GameCore::LocalizationString>;
        const auto range = std::equal_range(m_UnitNameParts.begin(), m_UnitNameParts.end(),
            UnitNamePart(part, GameCore::LocalizationString()),
            [](const UnitNamePart & lhs, const UnitNamePart & rhs) {
                return std::get<0>(lhs) < std::get<0>(rhs);
            });
#ifdef _WIN32
        const auto count = static_cast<unsigned short>(range.second - range.first);
        if (!count) return false;
#else
        // Clang 6 checks the low 16 bits of the element count before shifting.
        const auto bytes = reinterpret_cast<const char*>(range.second.base()) -
                           reinterpret_cast<const char*>(range.first.base());
        if ((bytes & 0xffff0) == 0) return false;
        const auto count = static_cast<unsigned short>(bytes >> 4);
#endif
        const unsigned short r = rndFcn(count, "NameManager::GetUnitNamePart");
        const UnitNamePart & value = range.first[r];
        out = std::get<1>(value);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a00d20
uint NameManager::GetUnitNamePrefix(const GameCore::Unit::Instance & unit) {
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    if (unitDefinition) {
        const uint promotionHash = unitDefinition->GetPromotionClassHash();
        if (promotionHash == 0xf3d8b4e2) return 0x5bf076e1;
        else if (promotionHash == 0xf8a352ea) return 0x3c911ac4;
        else if (promotionHash == 0x0d3ca786) return 0xcf985825;
        else if (promotionHash == 0x7c2e488b) return 0x689c153d;
    }
    return 0x5ec7dee4;
}

// Linux XP2 RVA 0x2a00da0
uint NameManager::GetUnitNameSuffix(const GameCore::Unit::Instance & unit) {
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    uint result = 0x5f1e0fcd;
    if (unitDefinition) {
        const uint domainHash = unitDefinition->GetDomainHash();
        const uint promotionHash = unitDefinition->GetPromotionClassHash();
        if (domainHash == 0xb6e1baac) {
            switch (promotionHash) {
            case 0x30fa72c3: result = 0x597a3134; break;
            case 0xf3d8b4e2: result = 0x9558e8d2; break;
            case 0xf8a352ea: result = 0x7e225b79; break;
            case 0x0d3ca786: result = 0xb914a956; break;
            case 0x99e11a9f:
            case 0x1ccacbf9: result = 0xba51fd63; break;
            case 0x7c2e488b: result = 0x6945c414; break;
            case 0xf056b486:
            case 0x15780fde: result = 0x61ad12f2; break;
            }
        } else if (domainHash == 0x643eada3) {
            result = 0x1968f1d9;
        } else if (domainHash == 0x5397d46f) {
            result = 0xd866c6eb;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a00eb0
bool NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit, uint prefix,
                                   uint suffix, GameCore::LocalizationString & out,
                                   GameCore::Random::RandomNumberDelegate rndFcn) {
    GameCore::LocalizationString base("LOC_UNITNAME_BASE_TEMPLATE");
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    const GameCore::Definition::Unit * const & unitDefinition =
        unitDefinitions.Find(static_cast<uint32_t>(unit.GetType()));
    if (unitDefinition && unitDefinition->GetPromotionClassHash() == 0xf3d8b4e2)
        base = "LOC_BANDNAME_BASE_TEMPLATE";

    GameCore::LocalizationString prefixName;
    GameCore::LocalizationString suffixName;
    bool result = GetUnitNamePart(unit, prefix, prefixName, rndFcn);
    if (result) result = GetUnitNamePart(unit, suffix, suffixName, rndFcn);
    if (result) out.Format("{%s << {%s} << {%s}}", base.c_str(), prefixName.c_str(), suffixName.c_str());
    return result;
}

// Linux XP2 RVA 0x2a01040
bool NameManager::GenerateUnitName(const GameCore::Unit::Instance & unit,
                                   GameCore::LocalizationString & out,
                                   GameCore::Random::RandomNumberDelegate rndFcn) {
    const uint prefix = GetUnitNamePrefix(unit);
    const uint suffix = GetUnitNameSuffix(unit);
    return GenerateUnitName(unit, prefix, suffix, out, rndFcn);
}

} // namespace GameCore::Game

namespace String {
// Linux XP2 RVA 0x2a00970
static bool IsNullOrEmpty(const char * text) {
    return !text || !*text;
}
} // namespace String

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a00460
void NameManager::RemoveDuplicates(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & names) const {
    names.erase(Collection::UnsortedUnique(names.begin(), names.end()), names.end());
}

// Linux XP2 RVA 0x2a004b0
void NameManager::RemoveCityNamesInUse(
    ::Types::Vector<GameCore::LocalizationString, ::Types::LinearAlloc::Default<1, 0>> & names) const {
    auto first = std::remove_if(names.begin(), names.end(), [this](const GameCore::LocalizationString & name) {
        return CityNameWasUsed(name);
    });
    names.erase(first, names.end());
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a00560
bool GameCore::Game::NameManager::CanUseUnusedCivilizationCityNames() const {
    return true;
}
