#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::UnitTrade::EventStream::Entry
namespace GameCore::Cache::UnitTrade::EventStream {
class Entry {
public:
    // XP2 declaration 0x280a600
    Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    int m_id;  // offset 0x4
    GameCore::UnitTrade::Reflection::Variants1 m_kVariants;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::UnitTrade::EventStream::Manager
namespace GameCore::Cache::UnitTrade::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x280a070
    Manager();
    // XP2 declaration 0x2809e70
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2809ee0
    static void Process(uint uiID);
    // XP2 declaration 0x2809f40
    static void Destroy(uint uiID);
    // XP2 declaration 0x2809f50
    static void Clear();
    // XP2 declaration 0x2809d00
    static void Initialize();
    // XP2 declaration 0x2809da0
    static void Uninitialize();
    // XP2 declaration 0x2809f60
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2809dc0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2809dd0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2809d50
    static void RegisterEvents();
    // XP2 declaration 0x2809db0
    static void UnregisterEvents();
    // XP2 declaration 0x2809fc0
    static void OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2809fd0
    static void OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
