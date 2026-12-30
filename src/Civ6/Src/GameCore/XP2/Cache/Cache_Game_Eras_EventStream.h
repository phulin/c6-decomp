#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::GameEras::EventStream {

enum class Type : uint { STREAM_TYPE = 1590344779, };

} // namespace GameCore::Cache::GameEras::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"

namespace GameCore::Cache::GameEras::EventStream {

struct Entry {
    GameCore::Cache::Game::Eras::Values m_kValues;
};

} // namespace GameCore::Cache::GameEras::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameEras::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274d360
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274d3a0
    static void Process(uint uiID);
    // XP2 declaration 0x274d400
    static void Destroy(uint uiID);
    // XP2 declaration 0x274d410
    static void Clear();
    // XP2 declaration 0x274d0d0
    static void Initialize();
    // XP2 declaration 0x274d290
    static void Uninitialize();
    // XP2 declaration 0x274d2b0
    virtual const char * GetName() const;
    // XP2 declaration 0x274d2c0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x274d120
    static void RegisterEvents();
    // XP2 declaration 0x274d2a0
    static void UnregisterEvents();
    // XP2 declaration 0x274d420
    static void OnGameEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d4a0
    static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d620
    static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d500
    static void OnPlayerEraScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d560
    static void PlayerEraTransitionBegins(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d5c0
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x274d480
    static void OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameEras::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameEras::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>;
} // namespace GameCore::Cache::GameEras::EventStream
