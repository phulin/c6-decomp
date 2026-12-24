#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameNationalParks/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream {

// Linux XP2 RVA 0x2765320
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_NATIONAL_PARKS");
    RegisterEvents();
}

// Linux XP2 RVA 0x2765420
const char * Manager::GetName() const {
    return "GameNationalParks";
}

} // namespace GameCore::Cache::GameNationalParks::EventStream
