#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerDiplomacy::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27cf400
    static void Initialize();
protected:
    // XP2 declaration 0x27cf450
    static void RegisterEvents();
public:
    // XP2 declaration 0x27cf6d0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27cf6e0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27cf6f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27cf700
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27cf7a0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27cf860
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27cf8e0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27cf8f0
    static void Clear();
protected:
    // XP2 declaration 0x27cf900
    // DWARF: static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTurnBegin(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cf910
    static void OnPlayerDiplomacyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27cf930
    // DWARF: static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDiplomacyPairUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cf950
    // DWARF: static void OnDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDiplomacyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cf960
    // DWARF: static void OnAllPlayerDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnAllPlayerDiplomacyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27cf9c0
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27cfa50
    // DWARF: static void OnDiplomacySessionUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDiplomacySessionUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27cfb20
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerDiplomacy::EventStream
