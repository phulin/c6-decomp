#include "GameCore/Cache/Game/Climate/EventStream/OneOffEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/CarbonSequesteredEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/DroughtEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/StormEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/ResourceConsumedEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/ClimateEventEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "au/GameCore/Cache/Game/Climate/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273cbc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.cpp",
        48, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_CLIMATE_EVENT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_RESOURCE_CONSUMED");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_STORM");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_DROUGHT");
    Dispatcher::RegisterEntryType("GAME_CLIMATE_CARBON_SEQUESTERED");
    RegisterEvents();
}

// Linux XP2 RVA 0x273ce80
const char * Manager::GetName() const {
    return "GameClimate";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ClimateEventEntry>, 1152> ms_aClimateEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ResourceConsumedEntry>, 768> ms_aResourceConsumedInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<StormEntry>, 2176> ms_aStormInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<DroughtEntry>, 1664> ms_aDroughtInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<CarbonSequesteredEntry>, 512> ms_aCarbonSequesteredInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<OneOffEntry>, 1408> ms_aOneOffInstances;

// Linux XP2 RVA 0x273ce20
void Manager::Uninitialize() {
    ms_aClimateEventInstances.destroy();
    ms_aResourceConsumedInstances.destroy();
    ms_aStormInstances.destroy();
    ms_aDroughtInstances.destroy();
    ms_aCarbonSequesteredInstances.destroy();
    ms_aOneOffInstances.destroy();
}

} // namespace GameCore::Cache::Game::Climate::EventStream
