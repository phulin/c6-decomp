#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerReligion::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e5b20
    static void Initialize();
protected:
    // XP2 declaration 0x27e5b70
    static void RegisterEvents();
public:
    // XP2 declaration 0x27e6120
    static void Uninitialize();
protected:
    // XP2 declaration 0x27e6130
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27e6140
    virtual const char * GetName() const;
    // XP2 declaration 0x27e6150
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27e61f0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e6290
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27e62f0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27e6300
    static void Clear();
protected:
    // XP2 declaration 0x27e6310
    // DWARF: static void OnFaithChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFaithChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e6350
    static void OnPlayerReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27e6370
    // DWARF: static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDistrictChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e6390
    // DWARF: static void OnFaithChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFaithChangedByUnit(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e63d0
    // DWARF: static void OnFaithChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFaithChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e6420
    // DWARF: static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGoodyHutReward(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27e6460
    static void PublishReligionCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e6550
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerReligion::EventStream
