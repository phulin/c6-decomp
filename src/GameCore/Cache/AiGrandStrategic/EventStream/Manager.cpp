#include "GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Manager.hpp"
#include "au/GameCore/Cache/AiGrandStrategic/EventStream/Manager.cpp.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 2688> ms_aEventInstances;

// Linux XP2 RVA 0x2706a80
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
