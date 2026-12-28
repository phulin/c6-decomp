#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "auto/GameCore/Unit/Instance.inl"
#include "GameCore/Unit/IInstanceID.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Cache/Unit/Trade.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitTrade/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809d00
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_TRADE");
    RegisterEvents();
}

// Linux XP2 RVA 0x2809dc0
const char * Manager::GetName() const {
    return "UnitTrade";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x2809da0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809fd0
void Manager::OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x6e4da9b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809e70
uint Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkUnit->GetOwner();
    value.data.m_id = pkUnit->GetID();
    GameCore::Cache::Unit::Trade::Fill(&pkUnit->GetTrade(), &value.data.m_kVariants);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2809dd0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x6e4da9b;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2809fc0
void Manager::OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x2809ee0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& units = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditUnits();
        units.Update(value.data, true);
        Destroy(uiID);
    }
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809f60
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    const auto add = Add(GameCore::Unit::CManager::GetUnit(kID), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x6e4da9b, add));
}

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809f40
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x2809d50
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xf210a56c, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitTrade::EventStream::Manager::OnUnitTradeCacheUpdate));
}

} // namespace GameCore::Cache::UnitTrade::EventStream
