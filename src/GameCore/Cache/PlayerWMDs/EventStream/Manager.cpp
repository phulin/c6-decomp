#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"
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
#include "GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerWMDs/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {

// Linux XP2 RVA 0x27f6380
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_WMDS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27f6440
const char * Manager::GetName() const {
    return "PlayerWMDs";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27f6420
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace GameCore::Cache::PlayerWMDs::EventStream {

// Linux XP2 RVA 0x27f6610
void Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x4e19834f) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace GameCore::Cache::PlayerWMDs::EventStream {

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace GameCore::Cache::PlayerWMDs::EventStream {

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace GameCore::Cache::PlayerWMDs::EventStream {

// Linux XP2 RVA 0x27f64f0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer) {
    GameCore::Cache::PlayerWMDs::EventStream::Entry entry;
    entry.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::WMDs::Fill(&pkPlayer->GetWMDs(), entry.m_kValues);
    return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>(entry)));
}

// Linux XP2 RVA 0x27f6450
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x4e19834f;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27f6600
void Manager::OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27f6580
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& wMDs = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditWMDs();
        wMDs.Update(value.data);
        Destroy(uiID);
    }
}

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace GameCore::Cache::PlayerWMDs::EventStream {

// Linux XP2 RVA 0x27f65e0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27f6630
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer));
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x4e19834f, add));
}

// Linux XP2 RVA 0x27f63d0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x23f12549, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerWMDs::EventStream::Manager::OnWMDCountChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerWMDs::EventStream::Manager::OnCacheUpdate));
}

} // namespace GameCore::Cache::PlayerWMDs::EventStream
