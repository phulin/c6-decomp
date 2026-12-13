#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::UnitArchaeology::EventStream::Entry
namespace GameCore::Cache::UnitArchaeology::EventStream {
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_id;  // offset 0x4
    GameCore::Cache::Unit::Archaeology::Variants m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitArchaeology::EventStream::Manager
namespace GameCore::Cache::UnitArchaeology::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fd200
    Manager();
    // XP2 declaration 0x27fd000
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fd070
    static void Process(uint uiID);
    // XP2 declaration 0x27fd0d0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27fd0e0
    static void Clear();
    // XP2 declaration 0x27fce50
    static void Initialize();
    // XP2 declaration 0x27fcf30
    static void Uninitialize();
    // XP2 declaration 0x27fd0f0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27fcf50
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27fcf60
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27fcea0
    static void RegisterEvents();
    // XP2 declaration 0x27fcf40
    static void UnregisterEvents();
    // XP2 declaration 0x27fd150
    static void OnUnitArchaeologyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27fd160
    static void OnUnitArchaeologyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
