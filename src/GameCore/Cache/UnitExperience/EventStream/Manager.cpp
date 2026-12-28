#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Cache/Unit/Experience.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Unit/IInstanceID.inl"
#include "auto/GameCore/Unit/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Cache/Unit/Experience.hpp"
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
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitExperience/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x28016e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_EXPERIENCE");
    RegisterEvents();
}

// Linux XP2 RVA 0x2801810
const char * Manager::GetName() const {
    return "UnitExperience";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x28017f0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801a20
void Manager::OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x1cb66348) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801820
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x1cb66348;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2801a10
void Manager::OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x2801930
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& units = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditUnits();
        units.Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2801730
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xa479f83f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa038d885, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x661109d9, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitExperience::EventStream::Manager::OnUnitExperienceCacheUpdate));
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x28018c0
uint Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkUnit->GetOwner();
    value.data.m_id = pkUnit->GetID();
    GameCore::Cache::Unit::Experience::Fill(&pkUnit->GetExperience(), value.data.m_kValues);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x28019b0
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    auto* unit = GameCore::Unit::CManager::GetUnit(kID);
    if (unit) {
        const auto add = Add(unit, C6_CACHE_FULL);
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x1cb66348, add));
    }
}

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801990
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::UnitExperience::EventStream
