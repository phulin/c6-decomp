#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/Type.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/MomentEntry.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/RebuildEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameHistoryManager/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275f9b0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.cpp",
        35, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HISTORY_REBUILD");
    Dispatcher::RegisterEntryType("GAME_HISTORY_MOMENT");
    RegisterEvents();
}

// Linux XP2 RVA 0x275fa90
const char * Manager::GetName() const {
    return "GameHistoryManager";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<RebuildEntry>, 768> ms_aRebuildEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<MomentEntry>, 1536> ms_aMomentEventInstances;

// Linux XP2 RVA 0x275fa60
void Manager::Uninitialize() {
    ms_aRebuildEventInstances.destroy();
    ms_aMomentEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fdb0
void Manager::OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType != 0xb40e1b81) {
        if (kEvent.kStreamID.hType == 0xa5fda3e0) {
            Process(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
            return;
        }
        return;
    }
    Process(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream
