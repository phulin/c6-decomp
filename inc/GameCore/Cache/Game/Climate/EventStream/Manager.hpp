#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Type.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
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
    virtual const char * GetName() const;
    // XP2 declaration 0x273ce90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x273cc40
    static void RegisterEvents();
    // XP2 declaration 0x273ce70
    static void UnregisterEvents();
    // XP2 declaration 0x273d8e0
    static void OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d910
    static void OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d930
    static void OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d960
    static void OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9c0
    static void OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9f0
    static void OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d990
    static void OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273da20
    static void OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d900
    static void OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Game::Climate::EventStream
