#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerTreasury::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f10e0
    static void Initialize();
protected:
    // XP2 declaration 0x27f1130
    static void RegisterEvents();
public:
    // XP2 declaration 0x27f16b0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27f16c0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27f16d0
    virtual const char * GetName() const;
    // XP2 declaration 0x27f16e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27f1780
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27f1850
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27f18b0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27f18c0
    static void Clear();
protected:
    // XP2 declaration 0x27f18d0
    // DWARF: static void OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27f1910
    static void OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27f1930
    // DWARF: static void OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByUnit(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27f1970
    // DWARF: static void OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByWMD(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27f1980
    // DWARF: static void OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27f19e0
    // DWARF: static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGoodyHutReward(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27f1a20
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f1b00
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerTreasury::EventStream
