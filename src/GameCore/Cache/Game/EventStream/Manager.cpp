#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GameEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/Game/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::EventStream {

// Linux XP2 RVA 0x274ed50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.cpp",
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME");
    Dispatcher::RegisterEntryType("GAME_PAUSE");
    Dispatcher::RegisterEntryType("GAME_PROPERTY");
    RegisterEvents();
}

// Linux XP2 RVA 0x274efd0
const char * Manager::GetName() const {
    return "Game";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<GameEntry>, 1920> ms_aGameEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<GamePauseEntry>, 384> ms_aGamePauseEventInstances;

// Linux XP2 RVA 0x274efa0
void Manager::Uninitialize() {
    ms_aGameEventInstances.destroy();
    ms_aGamePauseEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream {

// Linux XP2 RVA 0x274f300
void Manager::OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Game::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::Game::EventStream
