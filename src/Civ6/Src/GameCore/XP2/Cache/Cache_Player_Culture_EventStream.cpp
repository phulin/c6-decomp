#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Cache/PlayerCulture/EventStream/Manager.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.parts/EventEntryVector.hpp"
#include "au/GameCore/Cache/PlayerCulture/EventStream/Entries.cpp.h"

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cbd50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Culture_EventStream.cpp"),
        32, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_CULTURE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27cc3f0
const char * Manager::GetName() const {
    return "PlayerCulture";
}

// Linux XP2 RVA 0x27cc6e0
void Manager::PublishUpdate(uint hEvent, PlayerTypes ePlayer) {
    auto* player = GameCore::Player::Manager::GetInstance().EditValidPlayer(ePlayer);
    if (!player) return;
    const auto id = Add(player, C6_CACHE_FULL);
    if (id == ~0u) return;
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        hEvent, GameCore::Events::CacheEventStreamID(0x3afc843a, id));
}

// Linux XP2 RVA 0x27cc690
void Manager::OnCultureChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

// Linux XP2 RVA 0x27cc5e0
void Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc670
void Manager::OnCivicsUnlocked(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc680
void Manager::OnCultureUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc5b0
void Manager::OnCultureYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27cc5f0
void Manager::OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27cc630
void Manager::OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27cc5c0
void Manager::OnPlayerCultureCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x3afc843a) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27cbda0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x8aba2360, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureYieldChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x90fb33e4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x862d3681, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x77838837, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x44855c91, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd127ff37, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyObsoleted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd559f80d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnGovernmentPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa981150, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCivicsUnlocked), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x80f1366d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6e63a083, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf16721cf, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3feaad02, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x87667464, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc5613042, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xac2769a3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x486d648e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2b1ba0f8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x53f22816, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x10419f1f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe808a01e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc2f385c0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe66012a7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x418bc436, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xef1e2348, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe05ec908, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureChangedByCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd35e571d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureYieldChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureYieldChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe5999d60, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnCultureUpdated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerCulture::EventStream::Manager::OnPlayerCultureCacheUpdate));
}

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
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture.h"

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
