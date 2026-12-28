#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerTrade/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerTrade::EventStream {

// Linux XP2 RVA 0x27ef020
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_TRADE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ef1f0
const char * Manager::GetName() const {
    return "PlayerTrade";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x27ef130
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerTrade::EventStream

namespace GameCore::Cache::PlayerTrade::EventStream {

// Linux XP2 RVA 0x27ef330
void Manager::OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xac098bf9) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerTrade::EventStream

namespace GameCore::Cache::PlayerTrade::EventStream {

} // namespace GameCore::Cache::PlayerTrade::EventStream

namespace GameCore::Cache::PlayerTrade::EventStream {

// Linux XP2 RVA 0x27ef320
void Manager::OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishTradeCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

} // namespace GameCore::Cache::PlayerTrade::EventStream
