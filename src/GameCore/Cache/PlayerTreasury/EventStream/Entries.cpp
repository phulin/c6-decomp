#include "FixedPointT.inl"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Localization/String.hpp"
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/EventEntryVector.hpp"
#include "au/GameCore/Cache/PlayerTreasury/EventStream/Entries.cpp.h"

namespace GameCore::Cache::PlayerTreasury::EventStream {

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x27f1780
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    const auto& treasury = pkPlayer->GetTreasury();
    entry.m_ePlayer = pkPlayer->GetID();
    entry.m_GoldYield = treasury.CalculateGoldYield(true);
    entry.m_TotalMaintenance = treasury.CalculateTotalMaintenance(true);
    Player::Treasury::Fill(&treasury, &entry.m_kVariants);
    return id;
}

// Linux XP2 RVA 0x27f1850
void Manager::Process(uint uiID) {
    if (!ms_aEventInstances.is_element_valid(uiID)) return;
    const auto& entry = ms_aEventInstances[uiID].data;
    Context::EditPlayer(entry.m_ePlayer).EditTreasury().Update(entry, true);
    Destroy(uiID);
}

// Linux XP2 RVA 0x27f18b0
void Manager::Destroy(uint uiID) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27f16b0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerTreasury::EventStream

#ifdef _MSC_VER
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0xcdf04e2f;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

} // namespace GameCore::Cache::PlayerTreasury::EventStream
#endif
