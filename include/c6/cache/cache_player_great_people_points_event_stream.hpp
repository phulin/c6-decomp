#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry
namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {
class Entry {
public:
    // XP2 declaration 0x27db8e0
    Entry();
    // XP2 declaration 0x27dc2e0
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager
namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27db390
    Manager();
    // XP2 declaration 0x27db0f0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27db200
    static void Process(uint uiID);
    // XP2 declaration 0x27db260
    static void Destroy(uint uiID);
    // XP2 declaration 0x27db270
    static void Clear();
    // XP2 declaration 0x27db030
    static void Initialize();
    // XP2 declaration 0x27db0d0
    static void Uninitialize();
    // XP2 declaration 0x27db2b0
    static void PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27db150
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27db160
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27db080
    static void RegisterEvents();
    // XP2 declaration 0x27db0e0
    static void UnregisterEvents();
    // XP2 declaration 0x27db280
    static void OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27db290
    static void OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
