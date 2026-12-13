#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerDiplomacy::EventStream::Entry
namespace GameCore::Cache::PlayerDiplomacy::EventStream {
class Entry {
public:
    // XP2 declaration 0x27cfb90
    Entry();
    // XP2 declaration 0x27cfc10
    ~Entry();
    // XP2 declaration 0x27d0130
    Entry(GameCore::Cache::PlayerDiplomacy::EventStream::Entry &&);
    // XP2 declaration 0x27d0800
    Entry(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry &);
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::Player::Diplomacy::Values m_kValues;  // offset 0x8
    GameCore::Cache::AI::Diplomatic::Values m_kAIValues;  // offset 0xd50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::PlayerDiplomacy::EventStream::Manager
namespace GameCore::Cache::PlayerDiplomacy::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27cfb20
    Manager();
    // XP2 declaration 0x27cf7a0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27cf860
    static void Process(uint uiID);
    // XP2 declaration 0x27cf8e0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27cf8f0
    static void Clear();
    // XP2 declaration 0x27cf400
    static void Initialize();
    // XP2 declaration 0x27cf6d0
    static void Uninitialize();
    // XP2 declaration 0x27cf9c0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27cf6f0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x27cf700
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
protected:
    // XP2 declaration 0x27cf450
    static void RegisterEvents();
    // XP2 declaration 0x27cf6e0
    static void UnregisterEvents();
    // XP2 declaration 0x27cf900
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf930
    static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf960
    static void OnAllPlayerDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cfa50
    static void OnDiplomacySessionUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf950
    static void OnDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf910
    static void OnPlayerDiplomacyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
