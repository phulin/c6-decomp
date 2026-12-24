#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db030
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_GREATPEOPLEPOINTS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27db150
const char * Manager::GetName() const {
    return "PlayerGreatPeoplePoints";
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
