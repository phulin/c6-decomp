#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Cache/PlayerTreasury/EventStream/Manager.cpp.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.parts/EventEntryVector.hpp"
#include "au/GameCore/Cache/PlayerTreasury/EventStream/Entries.cpp.h"

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f10e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_Treasury_EventStream.cpp"),
        32, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_TREASURY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27f16d0
const char * Manager::GetName() const {
    return "PlayerTreasury";
}

// Linux XP2 RVA 0x27f1910
void Manager::OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xcdf04e2f) Process(kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x27f1980
void Manager::OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (Reporting::Event::IsInBlock(0xe05ec908) || Reporting::Event::IsInBlock(0xd559f80d)) return;
    if (pkEventData->kCity1.IsValid()) PublishUpdate(hEvent, static_cast<PlayerTypes>(pkEventData->kCity1.GetPlayer()));
}

// Linux XP2 RVA 0x27f1130
void Manager::RegisterEvents() {
    Dispatcher::Register(0x20f2116e, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x90fb33e4, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x862d3681, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x77838837, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x44855c91, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xd127ff37, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xd559f80d, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xb8515a41, OnTreasuryChangedByUnit, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x754cbd1b, OnTreasuryChangedByUnit, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x23f12549, OnTreasuryChangedByWMD, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xd8adfd71, OnTreasuryChangedByUnit, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xfa5b1159, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x53f22816, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x10419f1f, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xe808a01e, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xc2f385c0, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x418bc436, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xef1e2348, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xe66012a7, OnTreasuryChangedByCity, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x6e63a083, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xf16721cf, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xd35e571d, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x8953f126, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0xc08fc0f9, OnGoodyHutReward, OnPlayerTreasuryCacheUpdate);
    Dispatcher::Register(0x486d648e, OnTreasuryChanged, OnPlayerTreasuryCacheUpdate);
}

// Linux XP2 RVA 0x27f1a20
void Manager::PublishUpdate(uint hEvent, PlayerTypes ePlayer) {
    const auto id = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        hEvent, GameCore::Events::CacheEventStreamID(0xcdf04e2f, id));
}

// Linux XP2 RVA 0x27f19e0
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = pkEventData->kUnit1.GetPlayer();
    if (player == static_cast<GameCore::PlayerTypes>(-1)) {
        const auto player2 = pkEventData->kCity1.GetPlayer();
        if (player2 != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishUpdate(hEvent, player2);
            return;
        }
        return;
    }
    PublishUpdate(hEvent, player);
}

// Linux XP2 RVA 0x27f18d0
void Manager::OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (GameCore::Reporting::Event::IsInBlock(0xe05ec908) || GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27f1930
void Manager::OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) PublishUpdate(hEvent, pkEventData->kUnit1.GetPlayer());
}

// Linux XP2 RVA 0x27f1970
void Manager::OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->iData1 != -1) PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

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
