#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerReligion::EventStream::Entry
namespace GameCore::Cache::PlayerReligion::EventStream {
class Entry {
public:
    // XP2 declaration 0x27e6ae0
    Entry();
    // XP2 declaration 0x27e74f0
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::PlayerReligion::Reflection::Variants1 m_kVariants;  // offset 0x8
    GameAttribute m_FaithYield;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerReligion::EventStream::Manager
namespace GameCore::Cache::PlayerReligion::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e6550
    Manager();
    // XP2 declaration 0x27e61f0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e6290
    static void Process(uint uiID);
    // XP2 declaration 0x27e62f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e6300
    static void Clear();
    // XP2 declaration 0x27e5b20
    static void Initialize();
    // XP2 declaration 0x27e6120
    static void Uninitialize();
    // XP2 declaration 0x27e6460
    static void PublishReligionCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e6140
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27e6150
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27e5b70
    static void RegisterEvents();
    // XP2 declaration 0x27e6130
    static void UnregisterEvents();
    // XP2 declaration 0x27e6310
    static void OnFaithChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e63d0
    static void OnFaithChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6390
    static void OnFaithChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6420
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6370
    static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6350
    static void OnPlayerReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
