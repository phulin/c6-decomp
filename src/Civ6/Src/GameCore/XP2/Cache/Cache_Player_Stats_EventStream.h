#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerStats::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-2058047691), };

} // namespace GameCore::Cache::PlayerStats::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerStats_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerStats::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerStats::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerStats::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerStats::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27eab50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27eabf0
    static void Process(uint uiID);
    // XP2 declaration 0x27eac50
    static void Destroy(uint uiID);
    // XP2 declaration 0x27eac60
    static void Clear();
    // XP2 declaration 0x27ea8f0
    static void Initialize();
    // XP2 declaration 0x27eaa80
    static void Uninitialize();
    // XP2 declaration 0x27ead40
    static void PublishStatsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27eaaa0
    virtual const char * GetName() const;
    // XP2 declaration 0x27eaab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27ea940
    static void RegisterEvents();
    // XP2 declaration 0x27eaa90
    static void UnregisterEvents();
    // XP2 declaration 0x27eac70
    static void OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eacb0
    static void OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eacc0
    static void OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eace0
    static void OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27eac90
    static void OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerStats::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerStats::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerStats::EventStream::Entry>, 2688>;
} // namespace GameCore::Cache::PlayerStats::EventStream
