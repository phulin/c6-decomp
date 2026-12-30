#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {

enum class Type : uint { STREAM_TYPE = 1310294863, };

} // namespace GameCore::Cache::PlayerWMDs::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::WMDs::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f64f0
    static uint Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6580
    static void Process(uint uiID);
    // XP2 declaration 0x27f65e0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27f65f0
    static void Clear();
    // XP2 declaration 0x27f6380
    static void Initialize();
    // XP2 declaration 0x27f6420
    static void Uninitialize();
    // XP2 declaration 0x27f6630
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f6440
    virtual const char * GetName() const;
    // XP2 declaration 0x27f6450
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27f63d0
    static void RegisterEvents();
    // XP2 declaration 0x27f6430
    static void UnregisterEvents();
    // XP2 declaration 0x27f6600
    static void OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f6610
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerWMDs::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerWMDs::EventStream::Entry>, 768>;
} // namespace GameCore::Cache::PlayerWMDs::EventStream
