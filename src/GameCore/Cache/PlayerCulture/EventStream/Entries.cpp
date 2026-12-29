#include "GameCore/Player/GovernmentSlot.hpp"
#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameAttribute.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/EventEntryVector.hpp"
#include "au/GameCore/Cache/PlayerCulture/EventStream/Entries.cpp.h"

namespace GameCore::Cache::PlayerCulture::EventStream {

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x27cc4a0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    const auto& culture = pkPlayer->GetCulture();
    entry.m_ePlayer = pkPlayer->GetID();
    Player::Culture::Fill(&culture, entry.m_kValues);
    Player::Culture::GetTurnsLeftForCivics(&culture, entry.m_TurnsLeftForCivic, entry.m_kValues.m_CultureYield.Value());
    return id;
}

// Linux XP2 RVA 0x27cc3d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerCulture::EventStream

#ifdef _MSC_VER
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Culture.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x3afc843a;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::Process(uint id) {
    if (!ms_aEventInstances.is_element_valid(id)) return;
    const auto& entry = ms_aEventInstances[id].data;
    Context::EditPlayer(entry.m_ePlayer).EditCulture().Update(entry, true);
    Destroy(id);
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, id);
}

} // namespace GameCore::Cache::PlayerCulture::EventStream
#endif
