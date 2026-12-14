#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x273cbc0
    static void Initialize();
protected:
    // XP2 declaration 0x273cc40
    static void RegisterEvents();
public:
    // XP2 declaration 0x273ce20
    static void Uninitialize();
protected:
    // XP2 declaration 0x273ce70
    static void UnregisterEvents();
public:
    // XP2 declaration 0x273ce80
    virtual const char * GetName() const;
    // XP2 declaration 0x273ce90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x273d1b0
    static unsigned int Add(unsigned int hEvent, GameCore::Cache::Game::Climate::EventStream::Type eType, GameCore::Cache::Game::Climate::EventStream::Command eCommand, unsigned int uiID, bool bChildObjects);
    // XP2 declaration 0x273d580
    static void Process(GameCore::Cache::Game::Climate::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x273d830
    static void Destroy(GameCore::Cache::Game::Climate::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x273d8c0
    static void Clear();
protected:
    // XP2 declaration 0x273d8e0
    // DWARF: static void OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnResourceConsumedToMap(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d900
    static void OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x273d910
    // DWARF: static void OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnClimateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d930
    // DWARF: static void OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnStormAdded(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d960
    // DWARF: static void OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnStormChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d990
    // DWARF: static void OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCarbonSequestered(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d9c0
    // DWARF: static void OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDroughtAdded(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273d9f0
    // DWARF: static void OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDroughtRemoved(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x273da20
    // DWARF: static void OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnOneOff(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x273dd50
    Manager();
};

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
