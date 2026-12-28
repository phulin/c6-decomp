#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "Platform/Memory.hpp"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerTreasury/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f10e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.cpp",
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

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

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

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f1a20
void Manager::PublishUpdate(uint hEvent, PlayerTypes ePlayer) {
    const auto id = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        hEvent, GameCore::Events::CacheEventStreamID(0xcdf04e2f, id));
}

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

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

} // namespace GameCore::Cache::PlayerTreasury::EventStream
