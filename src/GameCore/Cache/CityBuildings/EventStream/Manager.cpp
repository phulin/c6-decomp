#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Map/Instance.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/City/InstanceYieldAccess.inl"
#include "GameCore/City/IInstanceID.inl"
#include "GameCore/City/IInstance.inl"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "auto/GameCore/Player/Cities.inl"
#include "auto/GameCore/Player/UnitID.inl"
#include "GameCore/Player/Instance.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/CityBuildings/EventStream/Manager.cpp.h"

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e570
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_Buildings_EventStream.cpp"),
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_BUILDINGS");
    RegisterEvents();
}

// Linux XP2 RVA 0x270e750
const char * Manager::GetName() const {
    return "CityBuildings";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x270e730
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e950
void Manager::OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x658f2ca0) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e760
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x658f2ca0;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x270e870
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditCities().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x270e5c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xe66012a7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe074eef4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnBuildingRemoved), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x379681d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnGreatPersonActivated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe05ec908, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityTransfered), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x44855c91, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd559f80d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildings::EventStream::Manager::OnCityBuildingsCacheUpdate));
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e800
uint Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkCity->GetOwner();
    value.data.m_id = pkCity->GetID();
    GameCore::Cache::City::Buildings::Fill(&pkCity->GetBuildings(), value.data.m_kValues);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x270e970
void Manager::OnBuildingRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    auto* map = GameCore::Context::Globals::GetMap();
    if (map) {
        auto* plot = map->GetPlot(pkEventData->kLocation);
        if (plot) {
            auto* city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
            if (city) {
                const auto add = Add(city, C6_CACHE_FULL);
                auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
                engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
            }
        }
    }
}

// Linux XP2 RVA 0x270eb30
void Manager::OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
}

// Linux XP2 RVA 0x270e8f0
void Manager::OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, add));
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e8d0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityBuildings::EventStream::Entry>, 1280> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270ea10
void Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto owner = pkEventData->kUnit1.GetOwner();
    if (GameCore::Player::Manager::GetInstance().IsValid(owner)) {
        for (auto& city : GameCore::Player::Manager::GetInstance().GetPlayer(owner).GetCities()) {
            const auto id = Add(GameCore::City::CManager::GetCity(city.GetComponentID()), C6_CACHE_FULL);
            GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, id));
        }
    }
}

// Linux XP2 RVA 0x270eb90
void Manager::OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908) && !GameCore::Reporting::Event::IsInBlock(0xd559f80d)) {
        const auto player = static_cast<GameCore::PlayerTypes>(pkEventData->iData1);
        if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
            for (auto& city : GameCore::Player::Manager::GetInstance().GetPlayer(player).GetCities()) {
                const auto id = Add(GameCore::City::CManager::GetCity(city.GetComponentID()), C6_CACHE_FULL);
                GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x658f2ca0, id));
            }
        }
    }
}

} // namespace GameCore::Cache::CityBuildings::EventStream
