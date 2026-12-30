#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::GameVictory::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1776510325), };

} // namespace GameCore::Cache::GameVictory::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"

namespace GameCore::Cache::GameVictory::EventStream {

class Entry {
public:
    GameCore::Cache::Game::VictoryManager::Values m_kValues;
};

} // namespace GameCore::Cache::GameVictory::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameVictory::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x276b440
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x276b490
    static void Process(uint uiID);
    // XP2 declaration 0x276b4f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x276b500
    static void Clear();
    // XP2 declaration 0x276b1f0
    static void Initialize();
    // XP2 declaration 0x276b370
    static void Uninitialize();
    // XP2 declaration 0x276b390
    virtual const char * GetName() const;
    // XP2 declaration 0x276b3a0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x276b240
    static void RegisterEvents();
    // XP2 declaration 0x276b380
    static void UnregisterEvents();
    // XP2 declaration 0x276b510
    static void OnPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x276b570
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameVictory::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameVictory::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameVictory::EventStream::Entry>, 640>;
} // namespace GameCore::Cache::GameVictory::EventStream
