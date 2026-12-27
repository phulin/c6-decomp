#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.cpp.h"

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

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x27db0d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
