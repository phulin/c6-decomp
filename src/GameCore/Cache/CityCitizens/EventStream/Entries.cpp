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
