#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::GameNationalParks::EventStream::Entry
namespace GameCore::Cache::GameNationalParks::EventStream {
class Entry {
public:
    // XP2 declaration 0x2765c30
    Entry();
    // XP2 declaration 0x27665f0
    ~Entry();
    GameCore::Cache::Game::NationalParks::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::GameNationalParks::EventStream::Manager
namespace GameCore::Cache::GameNationalParks::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2765690
    Manager();
    // XP2 declaration 0x27654d0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2765510
    static void Process(uint uiID);
    // XP2 declaration 0x2765570
    static void Destroy(uint uiID);
    // XP2 declaration 0x2765580
    static void Clear();
    // XP2 declaration 0x2765320
    static void Initialize();
    // XP2 declaration 0x2765400
    static void Uninitialize();
    // XP2 declaration 0x2765420
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2765430
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x2765370
    static void RegisterEvents();
    // XP2 declaration 0x2765410
    static void UnregisterEvents();
    // XP2 declaration 0x2765590
    static void OnNationalParksChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27655f0
    static void OnGameNationalParksCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
