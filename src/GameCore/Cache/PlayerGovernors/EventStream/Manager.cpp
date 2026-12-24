#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Linux XP2 RVA 0x27d8e70
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.cpp",
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_GOVERNORS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27d9050
const char * Manager::GetName() const {
    return "PlayerGovernors";
}

} // namespace GameCore::Cache::PlayerGovernors::EventStream
