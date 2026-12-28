#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/District/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/District/EventStream/Manager.cpp.h"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725cc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.cpp",
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("DISTRICT");
    RegisterEvents();
}

// Linux XP2 RVA 0x2725ee0
const char * Manager::GetName() const {
    return "District";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1664> ms_aEventInstances;

// Linux XP2 RVA 0x2725ec0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::District::EventStream

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2726120
void Manager::OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x80d3734) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::District::EventStream
