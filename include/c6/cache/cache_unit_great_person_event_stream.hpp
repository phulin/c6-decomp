#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::UnitGreatPerson::EventStream::Entry
namespace GameCore::Cache::UnitGreatPerson::EventStream {
class Entry {
public:
    // XP2 declaration 0x2803e60
    Entry();
    // XP2 declaration 0x2804820
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    int m_id;  // offset 0x4
    GameCore::UnitGreatPerson::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitGreatPerson::EventStream::Manager
namespace GameCore::Cache::UnitGreatPerson::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28038d0
    Manager();
    // XP2 declaration 0x28036d0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2803740
    static void Process(uint uiID);
    // XP2 declaration 0x28037a0
    static void Destroy(uint uiID);
    // XP2 declaration 0x28037b0
    static void Clear();
    // XP2 declaration 0x2803560
    static void Initialize();
    // XP2 declaration 0x2803600
    static void Uninitialize();
    // XP2 declaration 0x28037c0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2803620
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2803630
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x28035b0
    static void RegisterEvents();
    // XP2 declaration 0x2803610
    static void UnregisterEvents();
    // XP2 declaration 0x2803820
    static void OnUnitGreatPersonChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2803830
    static void OnUnitGreatPersonCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
