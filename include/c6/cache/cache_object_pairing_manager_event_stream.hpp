#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::ObjectPairing::EventStream::Entry
namespace GameCore::Cache::ObjectPairing::EventStream {
class Entry {
public:
    // XP2 declaration 0x27c5050
    Entry();
    // XP2 declaration 0x27c55e0
    Entry(GameCore::Cache::ObjectPairing::EventStream::Entry &&);
    // XP2 declaration 0x27c5be0
    Entry(const GameCore::Cache::ObjectPairing::EventStream::Entry &);
    uint eType;  // offset 0x0
    GameCore::Player::ComponentID m_kParent;  // offset 0x8
    GameCore::Player::ComponentID m_kChild;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::ObjectPairing::EventStream::Manager
namespace GameCore::Cache::ObjectPairing::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c4fe0
    Manager();
    // XP2 declaration 0x27c4d30
    static uint Add(uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4da0
    static void Process(uint uiID);
    // XP2 declaration 0x27c4e00
    static void Destroy(uint uiID);
    // XP2 declaration 0x27c4e10
    static void Clear();
    // XP2 declaration 0x27c4bc0
    static void Initialize();
    // XP2 declaration 0x27c4c60
    static void Uninitialize();
    // XP2 declaration 0x27c4c80
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27c4c90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27c4c10
    static void RegisterEvents();
    // XP2 declaration 0x27c4c70
    static void UnregisterEvents();
    // XP2 declaration 0x27c4ef0
    static void Publish(uint hEvent, uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4e20
    static void OnObjectPairingEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27c4ed0
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
