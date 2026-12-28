#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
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

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706aa0
const char * Manager::GetName() const {
    return "AI_GrandStrategic";
}

// Linux XP2 RVA 0x2706c60
void Manager::OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x2706c70
void Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x873f4784) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::AiGrandStrategic::EventStream
