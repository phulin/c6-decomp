#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "auto/GameCore/Map/Functions.inl"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/Type.hpp"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/ReactorEntry.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/FalloutEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/Manager.hpp"
#include "au/GameCore/Cache/Game/Fallout/EventStream/Manager.cpp.h"

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2752e20
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Fallout_Manager_EventStream.cpp"),
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_FALLOUT_MANAGER");
    Dispatcher::RegisterEntryType("GAME_REACTOR_MANAGER");
    RegisterEvents();
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<FalloutEntry>, 512> ms_aFalloutEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ReactorEntry>, 384> ms_aReactorEventInstances;

// Linux XP2 RVA 0x2752f00
void Manager::Uninitialize() {
    ms_aFalloutEventInstances.destroy();
    ms_aReactorEventInstances.destroy();
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2753220
void Manager::OnFalloutCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xdfd0a9eb) {
        ProcessFallout(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x2753270
void Manager::OnReactorCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xf39b08f7) {
        ProcessReactor(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2753060
uint Manager::AddFalloutEntry(int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork) {
    const auto alloc = ms_aFalloutEventInstances.Alloc();
    auto& value = ms_aFalloutEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_iPlotID = iPlotID;
    value.data.m_iFalloutTurnsRemaining = iFalloutTurnsRemaining;
    value.data.m_bPreventWork = bPreventWork;
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2752f30
const char * Manager::GetName() const {
    return "Fallout";
}

// Linux XP2 RVA 0x2752f40
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xdfd0a9eb;
    kList.back().m_uiAllocated = ms_aFalloutEventInstances.size();
    kList.back().m_uiReserved = ms_aFalloutEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aFalloutEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aFalloutEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xf39b08f7;
    kList.back().m_uiAllocated = ms_aReactorEventInstances.size();
    kList.back().m_uiReserved = ms_aReactorEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aReactorEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aReactorEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27531e0
void Manager::OnFalloutChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishFalloutUpdate(hEvent, GameCore::Map::GetInstance().GetPlotIndex(pkEventData->kLocation), pkEventData->iData1, pkEventData->iData2 > 0);
}

// Linux XP2 RVA 0x2753240
void Manager::OnReactorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishReactorUpdate(hEvent, GameCore::Map::GetInstance().GetPlotIndex(pkEventData->kLocation));
}

// Linux XP2 RVA 0x27530d0
void Manager::ProcessFallout(uint uiID) {
    if (ms_aFalloutEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aFalloutEventInstances[uiID];
        auto& falloutManager = GameCore::Cache::Context::EditGame().EditFalloutManager();
        falloutManager.UpdateFallout(value.data);
        Destroy(static_cast<GameCore::Cache::Game::Fallout::EventStream::Type>(-539973141), uiID);
    }
}

// Linux XP2 RVA 0x2753160
void Manager::ProcessReactor(uint uiID) {
    if (ms_aReactorEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aReactorEventInstances[uiID];
        auto& falloutManager = GameCore::Cache::Context::EditGame().EditFalloutManager();
        falloutManager.UpdateReactor(value.data);
        Destroy(static_cast<GameCore::Cache::Game::Fallout::EventStream::Type>(-207943433), uiID);
    }
}

// Linux XP2 RVA 0x2752e80
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x8e5e1e95, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Fallout::EventStream::Manager::OnFalloutCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x686fdce3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::Fallout::EventStream::Manager::OnReactorCacheUpdate));
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x2753130
void Manager::Destroy(GameCore::Cache::Game::Fallout::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Game::Fallout::EventStream::Type>(-207943433)) {
        if (eType == static_cast<GameCore::Cache::Game::Fallout::EventStream::Type>(-539973141)) {
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512> >(ms_aFalloutEventInstances, uiID);
            return;
        }
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384> >(ms_aReactorEventInstances, uiID);
}

// Linux XP2 RVA 0x2753290
void Manager::PublishFalloutUpdate(uint hEvent, int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork) {
    const auto addFalloutEntry = AddFalloutEntry(iPlotID, iFalloutTurnsRemaining, bPreventWork);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xdfd0a9eb, addFalloutEntry));
}

// Linux XP2 RVA 0x27532e0
void Manager::PublishReactorUpdate(uint hEvent, int iPlotID) {
    const auto addReactorEntry = AddReactorEntry(iPlotID);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xf39b08f7, addReactorEntry));
}

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

// Linux XP2 RVA 0x27530a0
uint Manager::AddReactorEntry(int iPlotID) {
    const auto id = ms_aReactorEventInstances.Alloc();
    ms_aReactorEventInstances[id].data.m_iPlotID = iPlotID;
    return id;
}

} // namespace GameCore::Cache::Game::Fallout::EventStream
