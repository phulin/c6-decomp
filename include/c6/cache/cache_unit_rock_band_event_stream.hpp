#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::UnitRockBand::EventStream::Entry
namespace GameCore::Cache::UnitRockBand::EventStream {
class Entry {
public:
    // XP2 declaration 0x2808b30
    Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_id;  // offset 0x4
    GameCore::UnitRockBand::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitRockBand::EventStream::Manager
namespace GameCore::Cache::UnitRockBand::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28085a0
    Manager();
    // XP2 declaration 0x28083a0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2808410
    static void Process(uint uiID);
    // XP2 declaration 0x2808470
    static void Destroy(uint uiID);
    // XP2 declaration 0x2808480
    static void Clear();
    // XP2 declaration 0x28081c0
    static void Initialize();
    // XP2 declaration 0x28082d0
    static void Uninitialize();
    // XP2 declaration 0x2808490
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x28082f0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2808300
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2808210
    static void RegisterEvents();
    // XP2 declaration 0x28082e0
    static void UnregisterEvents();
    // XP2 declaration 0x28084f0
    static void OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2808500
    static void OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
