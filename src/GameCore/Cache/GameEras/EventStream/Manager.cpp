#include "GameCore/Cache/GameEras/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameEras/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameEras/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameEras::EventStream {

// Linux XP2 RVA 0x274d0d0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ERAS");
    RegisterEvents();
}

// Linux XP2 RVA 0x274d2b0
const char * Manager::GetName() const {
    return "GameEras";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 74336> ms_aEventInstances;

// Linux XP2 RVA 0x274d290
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameEras::EventStream

namespace GameCore::Cache::GameEras::EventStream {

// Linux XP2 RVA 0x274d480
void Manager::OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x5ecabc4b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::GameEras::EventStream
