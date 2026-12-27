#include "GameCore/Cache/Map/EventStream/PlotAppealEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"
#include "GameCore/Cache/Map/EventStream/VisibilityEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Map/EventStream/Manager.hpp"
#include "au/GameCore/Cache/Map/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Map::EventStream {

// Linux XP2 RVA 0x27bbdd0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.cpp",
        103, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLOT");
    Dispatcher::RegisterEntryType("PLOT_PROPERTIES");
    Dispatcher::RegisterEntryType("PLOT_APPEAL");
    Dispatcher::RegisterEntryType("VISIBILITY");
    RegisterEvents();
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotEntry>, 1408> ms_aPlotEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<VisibilityEntry>, 640> ms_aVisibilityEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotPropertiesEntry>, 768> ms_aPlotPropertiesEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlotAppealEntry>, 512> ms_aPlotAppealEventInstances;

// Linux XP2 RVA 0x27bc440
void Manager::Uninitialize() {
    ms_aPlotEventInstances.destroy();
    ms_aVisibilityEventInstances.destroy();
    ms_aPlotPropertiesEventInstances.destroy();
    ms_aPlotAppealEventInstances.destroy();
}

} // namespace GameCore::Cache::Map::EventStream
