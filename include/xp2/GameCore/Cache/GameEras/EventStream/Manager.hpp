#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameEras::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274d0d0
    static void Initialize();
protected:
    // XP2 declaration 0x274d120
    static void RegisterEvents();
public:
    // XP2 declaration 0x274d290
    static void Uninitialize();
protected:
    // XP2 declaration 0x274d2a0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x274d2b0
    virtual const char * GetName() const;
    // XP2 declaration 0x274d2c0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x274d360
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274d3a0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x274d400
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x274d410
    static void Clear();
protected:
    // XP2 declaration 0x274d420
    // DWARF: static void OnGameEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGameEraChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274d480
    static void OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x274d4a0
    // DWARF: static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerAgeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274d500
    // DWARF: static void OnPlayerEraScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerEraScoreChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274d560
    // DWARF: static void PlayerEraTransitionBegins(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void PlayerEraTransitionBegins(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274d5c0
    // DWARF: static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTurnBegin(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274d620
    // DWARF: static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerDarkAgeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x274d700
    Manager();
};

} // namespace xp2::GameCore::Cache::GameEras::EventStream
