#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::CityCitizens::EventStream::Entry
namespace GameCore::Cache::CityCitizens::EventStream {
class Entry {
public:
    // XP2 declaration 0x2711100
    Entry();
    // XP2 declaration 0x2711ac0
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_id;  // offset 0x4
    GameCore::Cache::City::Citizens::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::CityCitizens::EventStream::Manager
namespace GameCore::Cache::CityCitizens::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2710b70
    Manager();
    // XP2 declaration 0x2710920
    static uint Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x2710990
    static void Process(uint uiID);
    // XP2 declaration 0x27109f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x2710a00
    static void Clear();
    // XP2 declaration 0x2710a90
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2710770
    static void Initialize();
    // XP2 declaration 0x2710850
    static void Uninitialize();
    // XP2 declaration 0x2710870
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2710880
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27107c0
    static void RegisterEvents();
    // XP2 declaration 0x2710860
    static void UnregisterEvents();
    // XP2 declaration 0x2710a10
    static void OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2710a70
    static void OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
