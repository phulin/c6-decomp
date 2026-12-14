#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameHistoryManager::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275f9b0
    static void Initialize();
protected:
    // XP2 declaration 0x275fa10
    static void RegisterEvents();
public:
    // XP2 declaration 0x275fa60
    static void Uninitialize();
protected:
    // XP2 declaration 0x275fa80
    static void UnregisterEvents();
public:
    // XP2 declaration 0x275fa90
    virtual const char * GetName() const;
    // XP2 declaration 0x275faa0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x275fbc0
    static unsigned int Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275fc50
    static void Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x275fd00
    static void Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x275fd30
    static void Clear();
protected:
    // XP2 declaration 0x275fd50
    // DWARF: static void OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGameHistoryMomentRecorded(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x275fdb0
    static void OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x275fed0
    Manager();
};

} // namespace xp2::GameCore::Cache::GameHistoryManager::EventStream
