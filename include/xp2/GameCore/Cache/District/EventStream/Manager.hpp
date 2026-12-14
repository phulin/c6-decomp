#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::District::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2725cc0
    static void Initialize();
protected:
    // XP2 declaration 0x2725d10
    static void RegisterEvents();
public:
    // XP2 declaration 0x2725ec0
    static void Uninitialize();
protected:
    // XP2 declaration 0x2725ed0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2725ee0
    virtual const char * GetName() const;
    // XP2 declaration 0x2725ef0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2725f90
    static unsigned int Add(GameCore::Cache::District::EventStream::Command eCommand, const GameCore::District::Instance * pkDistrict, bool bChildObjects);
    // XP2 declaration 0x2726040
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27260d0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27260e0
    static void Clear();
protected:
    // XP2 declaration 0x27260f0
    // DWARF: static void OnDistrictAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictAddedToMap(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2726120
    static void OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2726140
    // DWARF: static void OnDistrictRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictRemovedFromMap(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2726170
    // DWARF: static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27261a0
    // DWARF: static void OnDistrictDamageChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictDamageChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27261d0
    // DWARF: static void OnDistrictCombatChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictCombatChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2726200
    // DWARF: static void OnSiegeStatusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnSiegeStatusChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2726260
    // DWARF: static void OnObjectPairingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnObjectPairingChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x2726440
    Manager();
};

} // namespace xp2::GameCore::Cache::District::EventStream
