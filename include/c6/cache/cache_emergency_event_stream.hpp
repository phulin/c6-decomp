#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::EventStream::InstanceEntry
namespace GameCore::Cache::Emergency::EventStream {
class InstanceEntry {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::EventStream::Manager
namespace GameCore::Cache::Emergency::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2729030
    Manager();
    // XP2 declaration 0x2728cc0
    static uint Add(const GameCore::Emergency::Instance * pkInstance, bool bChildObjects);
    // XP2 declaration 0x2728cf0
    static uint AddManager(bool bChildObjects);
    // XP2 declaration 0x2728d70
    static void Process(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2728e00
    static void Destroy(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2728e30
    static void Clear();
    // XP2 declaration 0x2728870
    static void Initialize();
    // XP2 declaration 0x2728b60
    static void Uninitialize();
    // XP2 declaration 0x2728b90
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2728ba0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
    // XP2 declaration 0x2728ec0
    static void PublishInstanceCacheUpdate(uint hEvent, uint uiInstanceID);
    // XP2 declaration 0x2728ed0
    static void PublishManagerCacheUpdate(uint hEvent);
protected:
    // XP2 declaration 0x27288d0
    static void RegisterEvents();
    // XP2 declaration 0x2728b80
    static void UnregisterEvents();
    // XP2 declaration 0x2728e50
    static void OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e70
    static void OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e80
    static void OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e90
    static void OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728f20
    static void OnEmergencyCompleteParticipants(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728ea0
    static void OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728eb0
    static void OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e60
    static void OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Emergency::EventStream::ManagerEntry
namespace GameCore::Cache::Emergency::EventStream {
class ManagerEntry {
public:
    // XP2 declaration 0x2729150
    ManagerEntry();
    // XP2 declaration 0x27291d0
    ~ManagerEntry();
    // XP2 declaration 0x272a440
    ManagerEntry(GameCore::Cache::Emergency::EventStream::ManagerEntry &&);
    // XP2 declaration 0x272b1d0
    ManagerEntry(const GameCore::Cache::Emergency::EventStream::ManagerEntry &);
    GameCore::Cache::Emergency::Manager::Values m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold
