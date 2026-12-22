#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Player/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d1e90
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.cpp",
        46, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER");
    Dispatcher::RegisterEntryType("PLAYER_MANAGER");
    Dispatcher::RegisterEntryType("PLAYER_INITIALIZATION");
    RegisterEvents();
}

// Linux XP2 RVA 0x27d2370
const char * Manager::GetName() const {
    return "Player";
}

} // namespace GameCore::Cache::Player::EventStream
