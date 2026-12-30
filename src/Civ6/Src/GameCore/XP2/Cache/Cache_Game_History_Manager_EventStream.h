#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

enum class Type : uint { GAME_HISTORY_REBUILD = static_cast<uint>(-1274143871), GAME_HISTORY_MOMENT = static_cast<uint>(-1510104096), };

} // namespace GameCore::Cache::GameHistoryManager::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class RebuildEntry {
public:
    GameCore::Cache::Game::History::Manager::Values m_kValues;
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class MomentEntry {
public:
    GameCore::Cache::Game::History::Manager::Moment m_kValues;
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275fbc0
    static uint Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275fc50
    static void Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x275fd00
    static void Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x275fd30
    static void Clear();
    // XP2 declaration 0x275f9b0
    static void Initialize();
    // XP2 declaration 0x275fa60
    static void Uninitialize();
    // XP2 declaration 0x275fa90
    virtual const char * GetName() const;
    // XP2 declaration 0x275faa0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x275fa10
    static void RegisterEvents();
    // XP2 declaration 0x275fa80
    static void UnregisterEvents();
    static void OnGameEraChanged(uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *);
    // XP2 declaration 0x275fd50
    static void OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerAgeChanged(uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *);
    static void OnPlayerDarkAgeChanged(uint, const GameCore::Events::EventData1 *, const ::Data::TypedVariantMap *);
    // XP2 declaration 0x275fdb0
    static void OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {
using RebuildEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768>;
} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {
using MomentEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536>;
} // namespace GameCore::Cache::GameHistoryManager::EventStream
