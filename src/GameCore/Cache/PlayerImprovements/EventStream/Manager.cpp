#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerImprovements/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerImprovements::EventStream {

// Linux XP2 RVA 0x27dcb00
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.cpp",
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

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream {

// Linux XP2 RVA 0x27dcdc0
void Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xe37b0556) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream {

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream {

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream {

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
        auto& improvements = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditImprovements();
        improvements.Update(value.data);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27dcb50
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xa625c726, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementOwnershipChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe5b20b82, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnImprovementAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerImprovements::EventStream::Manager::OnCacheUpdate));
}

} // namespace GameCore::Cache::PlayerImprovements::EventStream

namespace GameCore::Cache::PlayerImprovements::EventStream {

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
