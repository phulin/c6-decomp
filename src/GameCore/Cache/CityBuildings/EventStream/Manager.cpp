#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/CityBuildings/EventStream/Manager.cpp.h"

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e570
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.cpp",
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_BUILDINGS");
    RegisterEvents();
}

// Linux XP2 RVA 0x270e750
const char * Manager::GetName() const {
    return "CityBuildings";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x270e730
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::CityBuildings::EventStream

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e950
void Manager::OnCityBuildingsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x658f2ca0) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::CityBuildings::EventStream
