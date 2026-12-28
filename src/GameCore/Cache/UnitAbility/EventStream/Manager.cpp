#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Unit/IInstanceID.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Cache/Unit/Ability.hpp"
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
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitAbility/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb280
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ABILITY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27fb380
const char * Manager::GetName() const {
    return "UnitAbility";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27fb360
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb580
void Manager::OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xf23d3447) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb430
uint Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkUnit->GetOwner();
    value.data.m_id = pkUnit->GetID();
    GameCore::Cache::Unit::Ability::Fill(pkUnit, &value.data.m_kVariants);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27fb390
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xf23d3447;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27fb570
void Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27fb490
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& units = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditUnits();
        units.Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27fb2d0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xa96df790, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7274f04b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitAbility::EventStream::Manager::OnUnitAbilityCacheUpdate));
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb510
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    auto* unit = GameCore::Unit::CManager::GetUnit(kID);
    if (unit) {
        const auto add = Add(unit, C6_CACHE_FULL);
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xf23d3447, add));
    }
}

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb4f0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::UnitAbility::EventStream
