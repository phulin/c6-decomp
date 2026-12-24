#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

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

} // namespace GameCore::Cache::CityBuildings::EventStream
