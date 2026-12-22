#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273cbc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.cpp",
        48, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_CLIMATE_EVENT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_RESOURCE_CONSUMED");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_STORM");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_DROUGHT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_CARBON_SEQUESTERED");
    RegisterEvents();
}

// Linux XP2 RVA 0x273ce80
const char * Manager::GetName() const {
    return "GameClimate";
}

} // namespace GameCore::Cache::Game::Climate::EventStream
