#include "GameCore/Events/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/PlayerTypes.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerStats/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27ea8f0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_STATS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27eaaa0
const char * Manager::GetName() const {
    return "PlayerStats";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x27eaa80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eac90
void Manager::OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x8554af35) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eac70
void Manager::OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishStatsCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eacc0
void Manager::OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData) {
        PublishStatsCacheUpdate(hEvent, pkEventData->kCity1.GetOwner());
        return;
    }
}

// Linux XP2 RVA 0x27eacb0
void Manager::OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishStatsCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27eace0
void Manager::OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData) {
        if (pkEventData->kUnit1.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishStatsCacheUpdate(hEvent, pkEventData->kUnit1.GetOwner());
            return;
        }
        if (pkEventData->kCity1.GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishStatsCacheUpdate(hEvent, pkEventData->kCity1.GetOwner());
            return;
        }
        return;
    }
}

} // namespace GameCore::Cache::PlayerStats::EventStream
