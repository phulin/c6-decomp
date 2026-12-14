#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Player::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d1e90
    static void Initialize();
protected:
    // XP2 declaration 0x27d1f00
    static void RegisterEvents();
public:
    // XP2 declaration 0x27d2330
    static void Uninitialize();
protected:
    // XP2 declaration 0x27d2360
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27d2370
    virtual const char * GetName() const;
    // XP2 declaration 0x27d2380
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27d2520
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d25e0
    static unsigned int AddManager(bool bChildObjects);
    // XP2 declaration 0x27d2630
    static unsigned int AddInitialization(GameCore::PlayerTypes ePlayer, bool bState, bool bChildObjects);
    // XP2 declaration 0x27d2670
    static void Process(GameCore::Cache::Player::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x27d2770
    static void Destroy(GameCore::Cache::Player::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x27d27b0
    static void Clear();
protected:
    // XP2 declaration 0x27d27e0
    // DWARF: static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTurnBegin(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2840
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27d2850
    // DWARF: static void OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalPlayerTurnBegin(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2870
    // DWARF: static void OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalPlayerTurnEnd(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2890
    // DWARF: static void OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnRemotePlayerTurnBegin(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d28a0
    // DWARF: static void OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnRemotePlayerTurnEnd(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d28b0
    // DWARF: static void OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalEndTurnBlockingChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d28d0
    // DWARF: static void OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalPlayerChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d28e0
    // DWARF: static void OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerConnectionChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d28f0
    // DWARF: static void OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerInitialized(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2930
    // DWARF: static void OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerUninitialized(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2940
    // DWARF: static void OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerDefeated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2960
    // DWARF: static void OnPlayerAliveChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerAliveChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d29b0
    // DWARF: static void OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerTurnActivated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d29c0
    // DWARF: static void OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerEraChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d29d0
    // DWARF: static void OnPlayerPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerPropertyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2a00
    // DWARF: static void OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerAgendaAdded(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d2a10
    // DWARF: static void OnTeamVictorious(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTeamVictorious(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27d2a90
    static void PublishCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d2b00
    static void PublishManagerCacheUpdate(unsigned int hEvent);
    // XP2 declaration 0x27d2b50
    static void PublishInitializationCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer, bool bState);
    // XP2 declaration 0x27d2d30
    Manager();
};

} // namespace xp2::GameCore::Cache::Player::EventStream
