#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Game::EventStream {

enum class Type : uint { GAME = static_cast<uint>(-364829753), GAME_PAUSE = 375721108, GAME_PROPERTY = 2079628353, };

} // namespace GameCore::Cache::Game::EventStream

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"

namespace GameCore::Cache::Game::EventStream {

class GameEntry {
public:
    GameCore::Cache::Game::Instance::Values m_kValues;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream {

class GamePauseEntry {
public:
    bool m_bNewState;
};

} // namespace GameCore::Cache::Game::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Game::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274f100
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274f170
    static uint AddPause(const GameCore::Game::Instance * pkGame, bool bState, bool bChildObjects);
    // XP2 declaration 0x274f1a0
    static void Process(GameCore::Cache::Game::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x274f240
    static void Destroy(GameCore::Cache::Game::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x274f280
    static void Clear();
    // XP2 declaration 0x274ed50
    static void Initialize();
    // XP2 declaration 0x274efa0
    static void Uninitialize();
    // XP2 declaration 0x274efd0
    virtual const char * GetName() const;
    // XP2 declaration 0x274efe0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x274edc0
    static void RegisterEvents();
    // XP2 declaration 0x274efc0
    static void UnregisterEvents();
    // XP2 declaration 0x274f2a0
    static void OnTurnChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f310
    static void OnGamePauseChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f380
    static void OnGamePropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274f300
    static void OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Game::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::EventStream {
using GameEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>;
} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream {
using GamePauseEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>;
} // namespace GameCore::Cache::Game::EventStream
