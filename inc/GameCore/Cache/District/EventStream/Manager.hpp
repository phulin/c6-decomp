#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::District { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "GameCore/Cache/District/EventStream/Command.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::District::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2725f90
    static uint Add(GameCore::Cache::District::EventStream::Command eCommand, const GameCore::District::Instance * pkDistrict, bool bChildObjects);
    // XP2 declaration 0x2726040
    static void Process(uint uiID);
    // XP2 declaration 0x27260d0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27260e0
    static void Clear();
    // XP2 declaration 0x2725cc0
    static void Initialize();
    // XP2 declaration 0x2725ec0
    static void Uninitialize();
    // XP2 declaration 0x2725ee0
    virtual const char * GetName() const;
    // XP2 declaration 0x2725ef0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2725d10
    static void RegisterEvents();
    // XP2 declaration 0x2725ed0
    static void UnregisterEvents();
    // XP2 declaration 0x27260f0
    static void OnDistrictAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2726140
    static void OnDistrictRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2726170
    static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27261a0
    static void OnDistrictDamageChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27261d0
    static void OnDistrictCombatChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2726200
    static void OnSiegeStatusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2726260
    static void OnObjectPairingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2726120
    static void OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::District::EventStream
