#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerReligion/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e5b20
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.cpp",
        32, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_RELIGION");
    RegisterEvents();
}

// Linux XP2 RVA 0x27e6140
const char * Manager::GetName() const {
    return "PlayerReligion";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x27e6120
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerReligion::EventStream
