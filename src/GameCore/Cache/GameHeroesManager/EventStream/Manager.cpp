#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

// Linux XP2 RVA 0x275c2a0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.cpp",
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x275c3d0
const char * Manager::GetName() const {
    return "GameHeroesManager";
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream
