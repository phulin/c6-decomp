#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::AiGrandStrategic::EventStream::Entry
namespace GameCore::Cache::AiGrandStrategic::EventStream {
class Entry {
public:
    // XP2 declaration 0x2707460
    Entry();
    // XP2 declaration 0x2707e20
    ~Entry();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AiGrandStrategic::EventStream::Manager
namespace GameCore::Cache::AiGrandStrategic::EventStream {
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2706d80
    Manager();
    // XP2 declaration 0x2706b50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x2706be0
    static void Process(uint uiID);
    // XP2 declaration 0x2706c40
    static void Destroy(uint uiID);
    // XP2 declaration 0x2706c50
    static void Clear();
    // XP2 declaration 0x27069a0
    static void Initialize();
    // XP2 declaration 0x2706a80
    static void Uninitialize();
    // XP2 declaration 0x2706aa0
    virtual const char * GetName() const;  // virtual slot 0
    // XP2 declaration 0x2706ab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;  // virtual slot 3
    // XP2 declaration 0x2706c90
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27069f0
    static void RegisterEvents();
    // XP2 declaration 0x2706a90
    static void UnregisterEvents();
    // XP2 declaration 0x2706c60
    static void OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2706c70
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};
}
#endif // XP2 scaffold
