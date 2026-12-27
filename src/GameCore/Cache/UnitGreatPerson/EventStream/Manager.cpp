#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Cache/UnitGreatPerson/EventStream/Manager.cpp.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

// Linux XP2 RVA 0x2803560
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_GREATPERSON");
    RegisterEvents();
}

// Linux XP2 RVA 0x2803620
const char * Manager::GetName() const {
    return "UnitGreatPerson";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 896> ms_aEventInstances;

// Linux XP2 RVA 0x2803600
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::UnitGreatPerson::EventStream
