#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.parts/EventEntryVector.hpp"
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
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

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
