#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerStats::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ea8f0
    static void Initialize();
protected:
    // XP2 declaration 0x27ea940
    static void RegisterEvents();
public:
    // XP2 declaration 0x27eaa80
    static void Uninitialize();
protected:
    // XP2 declaration 0x27eaa90
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27eaaa0
    virtual const char * GetName() const;
    // XP2 declaration 0x27eaab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27eab50
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27eabf0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27eac50
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27eac60
    static void Clear();
protected:
    // XP2 declaration 0x27eac70
    // DWARF: static void OnLocalPlayerStatsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalPlayerStatsChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27eac90
    static void OnPlayerStatsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27eacb0
    // DWARF: static void OnStatsChangedByPlayerEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnStatsChangedByPlayerEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27eacc0
    // DWARF: static void OnStatsChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnStatsChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27eace0
    // DWARF: static void OnStatsChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnStatsChangedByUnit(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27ead40
    static void PublishStatsCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27eae20
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerStats::EventStream
