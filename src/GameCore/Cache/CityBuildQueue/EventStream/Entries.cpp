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
