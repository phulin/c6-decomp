#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Emergency::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2728870
    static void Initialize();
protected:
    // XP2 declaration 0x27288d0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2728b60
    static void Uninitialize();
protected:
    // XP2 declaration 0x2728b80
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2728b90
    virtual const char * GetName() const;
    // XP2 declaration 0x2728ba0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2728cc0
    static unsigned int Add(const GameCore::Emergency::Instance * pkInstance, bool bChildObjects);
    // XP2 declaration 0x2728cf0
    static unsigned int AddManager(bool bChildObjects);
    // XP2 declaration 0x2728d70
    static void Process(GameCore::Cache::Emergency::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x2728e00
    static void Destroy(GameCore::Cache::Emergency::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x2728e30
    static void Clear();
protected:
    // XP2 declaration 0x2728e50
    // DWARF: static void OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyAvailable(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2728e60
    static void OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2728e70
    // DWARF: static void OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyAvailableParticipant(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2728e80
    // DWARF: static void OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyStarted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2728e90
    // DWARF: static void OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyComplete(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2728ea0
    // DWARF: static void OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyRejected(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2728eb0
    // DWARF: static void OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyPlayerScoreChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x2728ec0
    static void PublishInstanceCacheUpdate(unsigned int hEvent, unsigned int uiInstanceID);
    // XP2 declaration 0x2728ed0
    static void PublishManagerCacheUpdate(unsigned int hEvent);
protected:
    // XP2 declaration 0x2728f20
    // DWARF: static void OnEmergencyCompleteParticipants(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnEmergencyCompleteParticipants(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x2729030
    Manager();
};

} // namespace xp2::GameCore::Cache::Emergency::EventStream
