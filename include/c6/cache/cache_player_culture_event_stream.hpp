#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerCulture::EventStream::Entry
namespace GameCore::Cache::PlayerCulture::EventStream {
class Entry {
public:
    // XP2 declaration 0x27ccd60
    Entry();
    // XP2 declaration 0x27cd740
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::Culture::Values m_kValues;  // offset 0x8
    std::__1::vector<int, std::__1::allocator<int> > m_TurnsLeftForCivic;  // offset 0x148
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerCulture::EventStream::Manager
namespace GameCore::Cache::PlayerCulture::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27cc7d0
    Manager();
    // XP2 declaration 0x27cc4a0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27cc530
    static void Process(uint uiID);
    // XP2 declaration 0x27cc590
    static void Destroy(uint uiID);
    // XP2 declaration 0x27cc5a0
    static void Clear();
    // XP2 declaration 0x27cbd50
    static void Initialize();
    // XP2 declaration 0x27cc3d0
    static void Uninitialize();
    // XP2 declaration 0x27cc6e0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27cc3f0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27cc400
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27cbda0
    static void RegisterEvents();
    // XP2 declaration 0x27cc3e0
    static void UnregisterEvents();
    // XP2 declaration 0x27cc5b0
    static void OnCultureYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc5e0
    static void OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc5f0
    static void OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc630
    static void OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc670
    static void OnCivicsUnlocked(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc680
    static void OnCultureUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc690
    static void OnCultureChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cc5c0
    static void OnPlayerCultureCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
