#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/District/EventStream/Command.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "GameCore/Events/Functions.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/District/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/District/EventStream/Manager.cpp.h"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725cc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.cpp",
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("DISTRICT");
    RegisterEvents();
}

// Linux XP2 RVA 0x2725ee0
const char * Manager::GetName() const {
    return "District";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1664> ms_aEventInstances;

// Linux XP2 RVA 0x2725ec0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::District::EventStream

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2726120
void Manager::OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x80d3734) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::District::EventStream

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725f90
uint Manager::Add(GameCore::Cache::District::EventStream::Command eCommand, const GameCore::District::Instance * pkDistrict, bool bChildObjects) {
    if (pkDistrict) {
        GameCore::Cache::District::EventStream::Entry entry;
        GameCore::Cache::District::Instance::Fill(pkDistrict, &entry.m_kConstants);
        GameCore::Cache::District::Instance::Fill(pkDistrict, &entry.m_kVariants, false);
        entry.m_eCommand = eCommand;
        return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>(entry)));
    }
    return 0xffffffff;
}

// Linux XP2 RVA 0x2725ef0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x80d3734;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2726040
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& player = GameCore::Cache::Context::EditPlayer(value.data.m_kVariants.m_eOwner);
        auto& districts = player.EditDistricts();
        districts.Update(value.data, true);
        auto& cities = player.EditCities();
        auto* value2 = cities.Find(static_cast<unsigned int>(value.data.m_kVariants.m_iCityID));
        if (value2) {
            auto& districts2 = value2->EditDistricts();
            districts2.Update(value.data, true);
        }
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2725d10
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xc3183902, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfdf12323, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictRemovedFromMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6d7163b0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf74afc79, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictDamageChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x47261a7d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCombatChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfbada2c8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnSiegeStatusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x65f98bc8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnObjectPairingChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
}

} // namespace GameCore::Cache::District::EventStream

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x27260d0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::District::EventStream
