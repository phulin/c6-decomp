#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/ReactorEntry.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/FalloutEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/Manager.hpp"
#include "au/GameCore/Cache/Game/Fallout/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2752e20
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.cpp",
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_FALLOUT_MANAGER");
    Dispatcher::RegisterEntryType("GAME_REACTOR_MANAGER");
    RegisterEvents();
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<FalloutEntry>, 512> ms_aFalloutEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ReactorEntry>, 384> ms_aReactorEventInstances;

// Linux XP2 RVA 0x2752f00
void Manager::Uninitialize() {
    ms_aFalloutEventInstances.destroy();
    ms_aReactorEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2753220
void Manager::OnFalloutCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xdfd0a9eb) {
        ProcessFallout(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x2753270
void Manager::OnReactorCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xf39b08f7) {
        ProcessReactor(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x27531e0
void Manager::OnFalloutChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishFalloutUpdate(hEvent, GameCore::Map::GetInstance().GetPlotIndex(pkEventData->kLocation), pkEventData->iData1, pkEventData->iData2 > 0);
}

// Linux XP2 RVA 0x2753240
void Manager::OnReactorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishReactorUpdate(hEvent, GameCore::Map::GetInstance().GetPlotIndex(pkEventData->kLocation));
}

} // namespace GameCore::Cache::Game::Fallout::EventStream
