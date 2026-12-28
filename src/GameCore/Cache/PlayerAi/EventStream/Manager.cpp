#include "GameCore/Cache/PlayerAi/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/PlayerAi/EventStream/Manager.hpp"
#include "au/GameCore/Cache/PlayerAi/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerAi::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 3456> ms_aEventInstances;

// Linux XP2 RVA 0x27c6700
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerAi::EventStream

namespace GameCore::Cache::PlayerAi::EventStream {

// Linux XP2 RVA 0x27c6720
const char * Manager::GetName() const {
    return "AI_Player";
}

} // namespace GameCore::Cache::PlayerAi::EventStream
