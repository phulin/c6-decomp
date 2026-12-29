#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Cache/Game/History/Manager.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/Type.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/MomentEntry.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/RebuildEntry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
#include "au/GameCore/Cache/GameHistoryManager/EventStream/Manager.cpp.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275f9b0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_History_Manager_EventStream.cpp"),
        35, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HISTORY_REBUILD");
    Dispatcher::RegisterEntryType("GAME_HISTORY_MOMENT");
    RegisterEvents();
}

// Linux XP2 RVA 0x275fa90
const char * Manager::GetName() const {
    return "GameHistoryManager";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<RebuildEntry>, 768> ms_aRebuildEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<MomentEntry>, 1536> ms_aMomentEventInstances;

// Linux XP2 RVA 0x275fa60
void Manager::Uninitialize() {
    ms_aRebuildEventInstances.destroy();
    ms_aMomentEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fbc0
uint Manager::Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871)) {
            const auto alloc = ms_aRebuildEventInstances.Alloc();
            GameCore::Cache::Game::History::Manager::Fill(&GameCore::Game::History::Manager::Get(), ms_aRebuildEventInstances[static_cast<unsigned int>(alloc)].data.m_kValues, true);
            return static_cast<uint>(alloc);
        }
        return 0xffffffff;
    }
    const auto alloc2 = ms_aMomentEventInstances.Alloc();
    GameCore::Cache::Game::History::Manager::Fill(&GameCore::Game::History::Manager::Get(), ms_aMomentEventInstances[static_cast<unsigned int>(alloc2)].data.m_kValues, true);
    return static_cast<uint>(alloc2);
}

// Linux XP2 RVA 0x275faa0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xb40e1b81;
    kList.back().m_uiAllocated = ms_aRebuildEventInstances.size();
    kList.back().m_uiReserved = ms_aRebuildEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aRebuildEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aRebuildEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xa5fda3e0;
    kList.back().m_uiAllocated = ms_aMomentEventInstances.size();
    kList.back().m_uiReserved = ms_aMomentEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aMomentEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aMomentEventInstances.max_allocated();
}

// Linux XP2 RVA 0x275fdb0
void Manager::OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xb40e1b81 || kEvent.kStreamID.hType == 0xa5fda3e0) Process(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x275fd50
void Manager::OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096), GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xa5fda3e0, add));
    }
}

// Linux XP2 RVA 0x275fc50
void Manager::Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871) && ms_aRebuildEventInstances.is_element_valid(uiID)) {
            auto& value = ms_aRebuildEventInstances[uiID];
            auto& historyManager = GameCore::Cache::Context::EditGame().EditHistoryManager();
            historyManager.Update(value.data.m_kValues);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aMomentEventInstances.is_element_valid(uiID)) {
        auto& value2 = ms_aMomentEventInstances[uiID];
        auto& historyManager2 = GameCore::Cache::Context::EditGame().EditHistoryManager();
        historyManager2.Update(value2.data.m_kValues);
        Destroy(eType, uiID);
    }
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fd00
void Manager::Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871)) {
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768> >(ms_aRebuildEventInstances, uiID);
            return;
        }
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536> >(ms_aMomentEventInstances, uiID);
}

// Linux XP2 RVA 0x275fa10
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x4710f1a4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryMomentRecorded), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryCacheUpdate));
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream
