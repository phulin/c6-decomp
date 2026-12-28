#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Stats.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/PlayerTypes.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerStats/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27ea8f0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_STATS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27eaaa0
const char * Manager::GetName() const {
    return "PlayerStats";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x27eaa80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eac90
void Manager::OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x8554af35) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eac70
void Manager::OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishStatsCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eab50
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    GameCore::Cache::PlayerStats::EventStream::Entry entry;
    entry.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::Stats::Fill(&pkPlayer->GetStats(), &entry.m_kVariants);
    return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>(entry)));
}

// Linux XP2 RVA 0x27eaab0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x8554af35;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27eacc0
void Manager::OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData) PublishStatsCacheUpdate(hEvent, pkEventData->kCity1.GetOwner());
}

// Linux XP2 RVA 0x27eacb0
void Manager::OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishStatsCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27eace0
void Manager::OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData) {
        if (pkEventData->kUnit1.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishStatsCacheUpdate(hEvent, pkEventData->kUnit1.GetOwner());
            return;
        }
        if (pkEventData->kCity1.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) PublishStatsCacheUpdate(hEvent, pkEventData->kCity1.GetOwner());
    }
}

// Linux XP2 RVA 0x27eabf0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& stats = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditStats();
        stats.Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27ea940
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x11c07b90, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnLocalPlayerStatsChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd7b3572b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByPlayerEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByPlayerEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3182bc8e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x1a71e9f0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnStatsChangedByUnit), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerStats::EventStream::Manager::OnPlayerStatsCacheUpdate));
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eac50
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27ead40
void Manager::PublishStatsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x8554af35, add));
}

} // namespace GameCore::Cache::PlayerStats::EventStream
