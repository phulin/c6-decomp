#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameVictory::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x276b1f0
    static void Initialize();
protected:
    // XP2 declaration 0x276b240
    static void RegisterEvents();
public:
    // XP2 declaration 0x276b370
    static void Uninitialize();
protected:
    // XP2 declaration 0x276b380
    static void UnregisterEvents();
public:
    // XP2 declaration 0x276b390
    virtual const char * GetName() const;
    // XP2 declaration 0x276b3a0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x276b440
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x276b490
    static void Process(unsigned int uiID);
    // XP2 declaration 0x276b4f0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x276b500
    static void Clear();
protected:
    // XP2 declaration 0x276b510
    // DWARF: static void OnPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x276b570
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x276b610
    Manager();
};

} // namespace xp2::GameCore::Cache::GameVictory::EventStream
