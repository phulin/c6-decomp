#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Unit/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/Unit/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27fe7d0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.cpp",
        40, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ff220
const char * Manager::GetName() const {
    return "Unit";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4992> ms_aEventInstances;

// Linux XP2 RVA 0x27ff200
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Unit::EventStream
