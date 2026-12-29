#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/EventEntryVector.hpp"
#include "au/GameCore/Cache/CityCitizens/EventStream/Entries.cpp.h"

namespace GameCore::Cache::CityCitizens::EventStream {

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x2710920
uint Manager::Add(const GameCore::City::Instance * pkCity, bool bChildObjects) {
    const auto id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    entry.m_ePlayer = pkCity->GetOwner();
    entry.m_id = pkCity->GetID();
    City::Citizens::Fill(&pkCity->GetCitizens(), entry.m_kValues);
    return id;
}

// Linux XP2 RVA 0x2710850
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::CityCitizens::EventStream

#ifdef _MSC_VER
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"

namespace GameCore::Cache::CityCitizens::EventStream {

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x878f03af;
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

} // namespace GameCore::Cache::CityCitizens::EventStream
#endif
