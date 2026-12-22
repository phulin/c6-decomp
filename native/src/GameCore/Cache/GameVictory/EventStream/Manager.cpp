#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameVictory/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameVictory::EventStream {

// Linux XP2 RVA 0x276b1f0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.cpp",
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_VICTORY_MANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x276b390
const char * Manager::GetName() const {
    return "GameVictory";
}

} // namespace GameCore::Cache::GameVictory::EventStream
