#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGovernors::EventStream::Entry
namespace GameCore::Cache::PlayerGovernors::EventStream {
class Entry {
public:
    // XP2 declaration 0x27d93f0
    Entry();
    // XP2 declaration 0x27d9470
    ~Entry();
    // XP2 declaration 0x27d9980
    Entry(GameCore::Cache::PlayerGovernors::EventStream::Entry &&);
    // XP2 declaration 0x27da210
    Entry(const GameCore::Cache::PlayerGovernors::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::Governors::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGovernors::EventStream::Manager
namespace GameCore::Cache::PlayerGovernors::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d9380
    Manager();
    // XP2 declaration 0x27d9100
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d91a0
    static void Process(uint uiID);
    // XP2 declaration 0x27d9200
    static void Destroy(uint uiID);
    // XP2 declaration 0x27d9210
    static void Clear();
    // XP2 declaration 0x27d8e70
    static void Initialize();
    // XP2 declaration 0x27d9030
    static void Uninitialize();
    // XP2 declaration 0x27d92a0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d9050
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27d9060
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27d8ec0
    static void RegisterEvents();
    // XP2 declaration 0x27d9040
    static void UnregisterEvents();
    // XP2 declaration 0x27d9220
    static void OnGovernorAppointed(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9250
    static void OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9260
    static void OnGovernorPointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9270
    static void OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9280
    static void OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9290
    static void OnGovernorEjected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9230
    static void OnPlayerGovernorsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
