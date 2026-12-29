#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerImprovements::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream { class Entry; }

namespace GameCore::Cache::PlayerImprovements::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerImprovements::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::PlayerImprovements::EventStream {

// Linux XP2 RVA 0x27dcb00
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Improvements_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_IMPROVEMENTS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27dcbf0
const char * Manager::GetName() const {
    return "PlayerImprovements";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27dcbd0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x27dcdc0
void Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xe37b0556) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27dcca0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer) {
    GameCore::Cache::PlayerImprovements::EventStream::Entry entry;
    entry.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::Improvements::Fill(&pkPlayer->GetImprovements(), entry.m_kValues);
    return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>(entry)));
}

// Linux XP2 RVA 0x27dcc00
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xe37b0556;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27dcde0
void Manager::OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27dcdb0
void Manager::OnImprovementOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27dcd30
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditImprovements().Update(value.data);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27dcb50
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xa625c726, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementOwnershipChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe5b20b82, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate));
}

// Linux XP2 RVA 0x27dcd90
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerImprovements::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27dcdf0
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer));
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xe37b0556, add));
    }
}

} // namespace GameCore::Cache::PlayerImprovements::EventStream
