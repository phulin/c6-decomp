#include "GameCore/Cache/PlayerAi/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/PlayerAi/EventStream/Manager.hpp"

namespace GameCore::Cache::PlayerAi::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 3456> ms_aEventInstances;

// Linux XP2 RVA 0x27c6700
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerAi::EventStream
