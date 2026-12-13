#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluence::EventStream::Entry
namespace GameCore::Cache::PlayerInfluence::EventStream {
class Entry {
public:
    // XP2 declaration 0x27e09c0
    Entry();
    // XP2 declaration 0x27e0f40
    Entry(GameCore::Cache::PlayerInfluence::EventStream::Entry &&);
    // XP2 declaration 0x27e1570
    Entry(const GameCore::Cache::PlayerInfluence::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerInfluence::Reflection::Variants1 m_kVariants;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerInfluence::EventStream::Manager
namespace GameCore::Cache::PlayerInfluence::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e0950
    Manager();
    // XP2 declaration 0x27e06e0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e0750
    static void Process(uint uiID);
    // XP2 declaration 0x27e07b0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e07c0
    static void Clear();
    // XP2 declaration 0x27e0370
    static void Initialize();
    // XP2 declaration 0x27e0610
    static void Uninitialize();
    // XP2 declaration 0x27e0870
    static void PublishInfluenceCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e0630
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27e0640
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27e03c0
    static void RegisterEvents();
    // XP2 declaration 0x27e0620
    static void UnregisterEvents();
    // XP2 declaration 0x27e07d0
    static void OnInfluenceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0810
    static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0800
    static void OnLevyCounterChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0830
    static void OnInfluenceChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e07e0
    static void OnPlayerInfluenceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
