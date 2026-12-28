#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.cpp.h"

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

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27dea80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27dec90
void Manager::OnPlayerInfluenceMapCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x914ba068) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
