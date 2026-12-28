#include "GameCore/Cache/Game/Economic/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Economic/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/Game/Economic/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::Economic::EventStream {





static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 384> ms_aEventInstances;

// Linux XP2 RVA 0x2748900
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::Economic::EventStream
