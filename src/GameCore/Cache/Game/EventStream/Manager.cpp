#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::Game::EventStream {

// Linux XP2 RVA 0x274ed50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.cpp",
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME");
    Dispatcher::RegisterEntryType("GAME_PAUSE");
    Dispatcher::RegisterEntryType("GAME_PROPERTY");
    RegisterEvents();
}

// Linux XP2 RVA 0x274efd0
const char * Manager::GetName() const {
    return "Game";
}

} // namespace GameCore::Cache::Game::EventStream
