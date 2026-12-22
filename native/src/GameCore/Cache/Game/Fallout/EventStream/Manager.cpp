#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/Manager.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2752e20
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.cpp",
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_FALLOUT_MANAGER");
    Dispatcher::RegisterEntryType("GAME_REACTOR_MANAGER");
    RegisterEvents();
}

} // namespace GameCore::Cache::Game::Fallout::EventStream
