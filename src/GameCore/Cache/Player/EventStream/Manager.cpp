#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerInitializationEntry.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerManagerEntry.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Player/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/Player/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d1e90
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.cpp",
        46, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER");
    Dispatcher::RegisterEntryType("PLAYER_MANAGER");
    Dispatcher::RegisterEntryType("PLAYER_INITIALIZATION");
    RegisterEvents();
}

// Linux XP2 RVA 0x27d2370
const char * Manager::GetName() const {
    return "Player";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerEntry>, 2944> ms_aPlayerEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerManagerEntry>, 384> ms_aPlayerManagerEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerInitializationEntry>, 384> ms_aPlayerInitializationEventInstances;

// Linux XP2 RVA 0x27d2330
void Manager::Uninitialize() {
    ms_aPlayerEventInstances.destroy();
    ms_aPlayerManagerEventInstances.destroy();
    ms_aPlayerInitializationEventInstances.destroy();
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2840
void Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Player::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2850
void Manager::OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

// Linux XP2 RVA 0x27d2870
void Manager::OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

// Linux XP2 RVA 0x27d28b0
void Manager::OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d28d0
void Manager::OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x27d29c0
void Manager::OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d28e0
void Manager::OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d28a0
void Manager::OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2a00
void Manager::OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2890
void Manager::OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d29b0
void Manager::OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2940
void Manager::OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x27d28f0
void Manager::OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (GameCore::Cache::Player::Manager::GetInstance().IsInitialized()) {
        PublishInitializationCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1), true);
        return;
    }
}

// Linux XP2 RVA 0x27d2930
void Manager::OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishInitializationCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1), false);
}

} // namespace GameCore::Cache::Player::EventStream
