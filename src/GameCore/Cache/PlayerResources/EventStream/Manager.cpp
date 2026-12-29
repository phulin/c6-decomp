#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/InstanceResources.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "auto/GameCore/Player/UnitID.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityResourceAllocationArray.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerResources/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8970
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Resources_EventStream.cpp"),
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_RESOURCES");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e8b20
const char * Manager::GetName() const {
    return "PlayerResources";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4224> ms_aEventInstances;

// Linux XP2 RVA 0x27e8b00
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerResources::EventStream

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8cc0
void Manager::OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x8b1a1d66) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerResources::EventStream

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8bd0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::Resources::Fill(&pkPlayer->GetResources(), value.data.m_kValues, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27e8b30
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x8b1a1d66;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27e8ce0
void Manager::OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
}

// Linux XP2 RVA 0x27e8d00
void Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto owner = pkEventData->kUnit1.GetOwner();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (owner != static_cast<GameCore::PlayerTypes>(-1) && instance.IsValid(owner)) PublishUpdate(hEvent, owner);
}

// Linux XP2 RVA 0x27e8cb0
void Manager::OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27e8c30
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditResources().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27e89c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x1153df52, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3f5e7f8d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2842ce14, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnCityProductionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x379681d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnGreatPersonActivated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2c333ac8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerResources::EventStream::Manager::OnPlayerResourceCacheUpdate));
}

} // namespace GameCore::Cache::PlayerResources::EventStream

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8c90
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerResources::EventStream::Entry>, 4224> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27e8d50
void Manager::PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x8b1a1d66, add));
}

} // namespace GameCore::Cache::PlayerResources::EventStream
