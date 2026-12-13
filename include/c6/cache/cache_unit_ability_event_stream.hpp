#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::UnitAbility::EventStream::Entry
namespace GameCore::Cache::UnitAbility::EventStream {
class Entry {
public:
    // XP2 declaration 0x27fbbb0
    Entry();
    // XP2 declaration 0x27fc570
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_id;  // offset 0x4
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitAbility::EventStream::Manager
namespace GameCore::Cache::UnitAbility::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fb620
    Manager();
    // XP2 declaration 0x27fb430
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fb490
    static void Process(uint uiID);
    // XP2 declaration 0x27fb4f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27fb500
    static void Clear();
    // XP2 declaration 0x27fb280
    static void Initialize();
    // XP2 declaration 0x27fb360
    static void Uninitialize();
    // XP2 declaration 0x27fb510
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27fb380
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27fb390
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27fb2d0
    static void RegisterEvents();
    // XP2 declaration 0x27fb370
    static void UnregisterEvents();
    // XP2 declaration 0x27fb570
    static void OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27fb580
    static void OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
