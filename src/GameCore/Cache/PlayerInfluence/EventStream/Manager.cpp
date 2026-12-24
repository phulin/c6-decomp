#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream {

// Linux XP2 RVA 0x27e0370
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_INFLUENCE");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e0630
const char * Manager::GetName() const {
    return "PlayerInfluence";
}

} // namespace GameCore::Cache::PlayerInfluence::EventStream
