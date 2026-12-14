#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameHeroesManager::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275c2a0
    static void Initialize();
protected:
    // XP2 declaration 0x275c2f0
    static void RegisterEvents();
public:
    // XP2 declaration 0x275c3b0
    static void Uninitialize();
protected:
    // XP2 declaration 0x275c3c0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x275c3d0
    virtual const char * GetName() const;
    // XP2 declaration 0x275c3e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x275c480
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275c4c0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x275c520
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x275c530
    static void Clear();
protected:
    // XP2 declaration 0x275c540
    // DWARF: static void OnHeroDiscovered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnHeroDiscovered(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x275c5a0
    static void OnGameHeroesManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x275c5c0
    // DWARF: static void OnHeroUnitCreated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnHeroUnitCreated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x275c620
    // DWARF: static void OnPlayerCanConstructChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerCanConstructChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x275c700
    Manager();
};

} // namespace xp2::GameCore::Cache::GameHeroesManager::EventStream
