#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27de9e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_INFLUENCE_MAP");
    RegisterEvents();
}

// Linux XP2 RVA 0x27deaa0
const char * Manager::GetName() const {
    return "PlayerInfluenceMap";
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
