#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/EventEntryVector.hpp"
#include "au/GameCore/Cache/CityBuildQueue/EventStream/Entries.cpp.h"

namespace GameCore::Cache::CityBuildQueue::EventStream {

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x270c380
uint Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    const auto id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    entry.m_ePlayer = pkCity->GetOwner();
    entry.m_id = pkCity->GetID();
    City::BuildQueue::Fill(&pkCity->GetBuildQueue(), entry.m_kValues);
    return id;
}

// Linux XP2 RVA 0x270c2b0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

#ifdef _MSC_VER
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x5253e6ee;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::Process(uint id) {
    if (!ms_aEventInstances.is_element_valid(id)) return;
    const auto& entry = ms_aEventInstances[id].data;
    Context::EditPlayer(entry.m_ePlayer).EditCities().Update(entry, true);
    Destroy(id);
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, id);
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream
#endif
