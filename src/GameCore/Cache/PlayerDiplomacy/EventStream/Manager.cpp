#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerDiplomacy/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Linux XP2 RVA 0x27cf400
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.cpp",
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_DIPLOMACY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27cf6f0
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 71168> ms_aEventInstances;

// Linux XP2 RVA 0x27cf6d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
