#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Economic::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::Economic::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Economic::EventStream::Entry>, 384>;

} // namespace GameCore::Cache::Game::Economic::EventStream

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Cache\Cache_Game_EconomicManager_EventStream.cpp)", "Core/Cache/Cache_Game_EconomicManager_EventStream.cpp");

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::Cache::Game::Economic::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 384> ms_aEventInstances;

// Linux XP2 RVA 0x2748900
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::Economic::EventStream

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
namespace GameCore::Cache::Game::Economic::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        kSourceFile,
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}

void Manager::RegisterEvents() {
    Dispatcher::Register(0xe5b20b82, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xb1a27578, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xa625c726, Dispatcher::SendEventHandler(OnImprovementChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xf391d7b3, Dispatcher::SendEventHandler(OnImprovementVisibilityChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
    Dispatcher::Register(0xd924d25e, Dispatcher::SendEventHandler(OnCorporationNameChanged),
                         Dispatcher::CacheEventHandler(OnEconomicManagerCacheUpdate));
}

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0x0ad4a6c3;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::OnEconomicManagerCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == 0x0ad4a6c3) Process(event.kStreamID.uiID);
}

void Manager::Process(uint id) {
    if (ms_aEventInstances.is_element_valid(id)) {
        const auto& entry = ms_aEventInstances[id].data;
        Context::EditGame().EditEconomicManager().Update(entry);
        Destroy(id);
    }
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode<decltype(ms_aEventInstances)>(ms_aEventInstances, id);
}

uint Manager::Add(int plot, ImprovementTypes type) {
    const uint id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    entry.m_iPlotID = plot;
    entry.eImprovement = type;
    return id;
}

void Manager::PublishUpdate(uint event, int plot, ImprovementTypes type) {
    uint id = Add(plot, type);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0x0ad4a6c3, id));
}

void Manager::OnImprovementChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

void Manager::OnImprovementVisibilityChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

void Manager::OnCorporationNameChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishUpdate(event, GameCore::Map::Edit().GetPlotIndex(data->kLocation), ImprovementTypes(data->iData1));
}

} // namespace GameCore::Cache::Game::Economic::EventStream
#endif

namespace GameCore::Cache::Game::Economic::EventStream {

// Linux XP2 RVA 0x2748920
const char * Manager::GetName() const {
    return "EconomicManager";
}

} // namespace GameCore::Cache::Game::Economic::EventStream

#ifndef _MSC_VER
namespace GameCore::Cache::Game::Economic::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        kSourceFile,
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}

} // namespace GameCore::Cache::Game::Economic::EventStream
#endif
