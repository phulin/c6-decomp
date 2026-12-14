#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Game::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x274ed50
    static void Initialize();
protected:
    // XP2 declaration 0x274edc0
    static void RegisterEvents();
public:
    // XP2 declaration 0x274efa0
    static void Uninitialize();
protected:
    // XP2 declaration 0x274efc0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x274efd0
    virtual const char * GetName() const;
    // XP2 declaration 0x274efe0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x274f100
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x274f170
    static unsigned int AddPause(const GameCore::Game::Instance * pkGame, bool bState, bool bChildObjects);
    // XP2 declaration 0x274f1a0
    static void Process(GameCore::Cache::Game::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x274f240
    static void Destroy(GameCore::Cache::Game::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x274f280
    static void Clear();
protected:
    // XP2 declaration 0x274f2a0
    // DWARF: static void OnTurnChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTurnChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274f300
    static void OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x274f310
    // DWARF: static void OnGamePauseChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGamePauseChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x274f380
    // DWARF: static void OnGamePropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGamePropertyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x274f4e0
    Manager();
};

} // namespace xp2::GameCore::Cache::Game::EventStream
