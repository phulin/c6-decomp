#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class CarbonSequesteredEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class ClimateEventEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::ClimateEventUpdateData m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::DroughtEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class DroughtEntry {
public:
    // XP2 declaration 0x273e0d0
    DroughtEntry();
    // XP2 declaration 0x273e150
    ~DroughtEntry();
    // XP2 declaration 0x2743190
    DroughtEntry(GameCore::Cache::Game::Climate::EventStream::DroughtEntry &&);
    // XP2 declaration 0x27435a0
    DroughtEntry(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry &);
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::DroughtUpdateData m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::Manager
namespace GameCore::Cache::Game::Climate::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x273dd50
    Manager();
    // XP2 declaration 0x273d1b0
    static uint Add(uint hEvent, GameCore::Cache::Game::Climate::EventStream::Type eType, GameCore::Cache::Game::Climate::EventStream::Command eCommand, uint uiID, bool bChildObjects);
    // XP2 declaration 0x273d580
    static void Process(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x273d830
    static void Destroy(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x273d8c0
    static void Clear();
    // XP2 declaration 0x273cbc0
    static void Initialize();
    // XP2 declaration 0x273ce20
    static void Uninitialize();
    // XP2 declaration 0x273ce80
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x273ce90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x273cc40
    static void RegisterEvents();
    // XP2 declaration 0x273ce70
    static void UnregisterEvents();
    // XP2 declaration 0x273d8e0
    static void OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d910
    static void OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d930
    static void OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d960
    static void OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9c0
    static void OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9f0
    static void OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d990
    static void OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273da20
    static void OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d900
    static void OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::OneOffEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class OneOffEntry {
public:
    // XP2 declaration 0x273e1c0
    OneOffEntry();
    // XP2 declaration 0x273e240
    ~OneOffEntry();
    // XP2 declaration 0x2743d50
    OneOffEntry(GameCore::Cache::Game::Climate::EventStream::OneOffEntry &&);
    // XP2 declaration 0x2744140
    OneOffEntry(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry &);
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::OneOffUpdateData m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class ResourceConsumedEntry {
public:
    // XP2 declaration 0x273dfd0
    ResourceConsumedEntry();
    // XP2 declaration 0x2742360
    ResourceConsumedEntry(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &&);
    // XP2 declaration 0x2742940
    ResourceConsumedEntry(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &);
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::ResourceConsumedUpdateData m_kValues;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Climate::EventStream::StormEntry
namespace GameCore::Cache::Game::Climate::EventStream {
class StormEntry {
public:
    // XP2 declaration 0x273e040
    StormEntry();
    // XP2 declaration 0x273e0c0
    ~StormEntry();
    // XP2 declaration 0x2742b50
    StormEntry(GameCore::Cache::Game::Climate::EventStream::StormEntry &&);
    // XP2 declaration 0x2742f60
    StormEntry(const GameCore::Cache::Game::Climate::EventStream::StormEntry &);
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // offset 0x0
    GameCore::Cache::Game::Climate::StormUpdateData m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold
