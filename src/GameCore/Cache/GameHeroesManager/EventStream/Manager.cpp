#include "GameCore/Cache/GameHeroesManager/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameHeroesManager/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {





static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x275c3b0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream
