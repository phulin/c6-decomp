#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Unit::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fe7d0
    static void Initialize();
protected:
    // XP2 declaration 0x27fe820
    static void RegisterEvents();
public:
    // XP2 declaration 0x27ff200
    static void Uninitialize();
protected:
    // XP2 declaration 0x27ff210
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27ff220
    virtual const char * GetName() const;
    // XP2 declaration 0x27ff230
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27ff2d0
    static unsigned int Add(GameCore::Cache::Unit::EventStream::Command eCommand, const GameCore::Unit::Instance * pkUnit, unsigned int uiMapLayer, bool bChildObjects);
    // XP2 declaration 0x27ff3b0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27ff410
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27ff420
    static void Clear();
protected:
    // XP2 declaration 0x27ff430
    // DWARF: static void OnUnitUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitUpdateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff440
    static void OnUnitCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27ff460
    // DWARF: static void OnUnitCreateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitCreateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff470
    // DWARF: static void OnUnitDestroyEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitDestroyEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff480
    // DWARF: static void OnFormationUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFormationUpdateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff590
    // DWARF: static void OnPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerUnitsUpdateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff650
    // DWARF: static void OnLocalPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLocalPlayerUnitsUpdateEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff730
    // DWARF: static void OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernmentPolicyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff760
    // DWARF: static void OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernmentPolicyObsoleted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff790
    // DWARF: static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnResearchCompleted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff7a0
    // DWARF: static void OnCivicCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCivicCompleted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff7b0
    // DWARF: static void OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerAgeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff7c0
    // DWARF: static void OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerDarkAgeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff7d0
    // DWARF: static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGoodyHutReward(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff800
    // DWARF: static void OnBarbarianSpottedCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnBarbarianSpottedCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ff830
    // DWARF: static void OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitAbilityChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27ff860
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27ff8e0
    static void PublishCreate(unsigned int hEvent, const GameCore::Player::ComponentID & kID, unsigned int uiMapLayer);
    // XP2 declaration 0x27ff990
    static void PublishDestroy(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27ffa70
    Manager();
};

} // namespace xp2::GameCore::Cache::Unit::EventStream
