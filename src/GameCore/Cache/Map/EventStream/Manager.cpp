#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Map/EventStream/Manager.hpp"

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbdd0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.cpp",
        103, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLOT");
    Dispatcher::RegisterEntryType("PLOT_PROPERTIES");
    Dispatcher::RegisterEntryType("PLOT_APPEAL");
    Dispatcher::RegisterEntryType("VISIBILITY");
    RegisterEvents();
}

} // namespace GameCore::Cache::Map::EventStream
