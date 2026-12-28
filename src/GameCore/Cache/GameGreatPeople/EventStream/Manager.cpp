#include "GameCore/Cache/GameGreatPeople/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameGreatPeople/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameGreatPeople/EventStream/Manager.cpp.h"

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

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x27591d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameGreatPeople::EventStream

namespace GameCore::Cache::GameGreatPeople::EventStream {

// Linux XP2 RVA 0x27593c0
void Manager::OnGameGreatPeopleCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xae498b64) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::GameGreatPeople::EventStream
