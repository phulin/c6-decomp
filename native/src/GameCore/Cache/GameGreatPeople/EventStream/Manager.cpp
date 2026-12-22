#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameGreatPeople/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

// Linux XP2 RVA 0x2759130
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_GREAT_PEOPLE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27591f0
const char * Manager::GetName() const {
    return "GameGreatPeople";
}

} // namespace GameCore::Cache::GameGreatPeople::EventStream
