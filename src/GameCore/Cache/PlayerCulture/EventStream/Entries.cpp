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
