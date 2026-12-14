#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

extern KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 3840> ms_aEventInstances;

// Linux XP2 RVA 0x27f1b00 (implicit default constructor)
class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    static void Initialize();
protected:
    static void RegisterEvents();
public:
    // XP2 declaration 0x27f16b0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27f16c0
    static void UnregisterEvents();
public:
    virtual const char * GetName() const;
    // XP2 declaration 0x27f16e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    static void Process(unsigned int uiID);
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27f18c0
    static void Clear();
protected:
    // XP2 declaration 0x27f18d0
    // DWARF: static void OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27f1930
    // DWARF: static void OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByUnit(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1970
    // DWARF: static void OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByWMD(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // DWARF: static void OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTreasuryChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f19e0
    // DWARF: static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGoodyHutReward(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
public:
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Cache::PlayerTreasury::EventStream
