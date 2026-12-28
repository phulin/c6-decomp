#include "GameCore/Cache/GameVictory/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameVictory/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameVictory/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameVictory::EventStream {

// Linux XP2 RVA 0x276b1f0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.cpp",
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_VICTORY_MANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x276b390
const char * Manager::GetName() const {
    return "GameVictory";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x276b370
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameVictory::EventStream

namespace GameCore::Cache::GameVictory::EventStream {

// Linux XP2 RVA 0x276b570
void Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x961c9a8b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::GameVictory::EventStream
