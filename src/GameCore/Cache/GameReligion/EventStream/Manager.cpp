#include "GameCore/Cache/GameReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameReligion/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameReligion/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27684e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_RELIGION");
    RegisterEvents();
}

// Linux XP2 RVA 0x2768610
const char * Manager::GetName() const {
    return "GameReligion";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27685f0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameReligion::EventStream

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27687e0
void Manager::OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xe0537466) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::GameReligion::EventStream
