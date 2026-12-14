#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerInfluence::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e0370
    static void Initialize();
protected:
    // XP2 declaration 0x27e03c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27e0610
    static void Uninitialize();
protected:
    // XP2 declaration 0x27e0620
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27e0630
    virtual const char * GetName() const;
    // XP2 declaration 0x27e0640
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27e06e0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e0750
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27e07b0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27e07c0
    static void Clear();
protected:
    // XP2 declaration 0x27e07d0
    // DWARF: static void OnInfluenceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnInfluenceChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e07e0
    static void OnPlayerInfluenceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27e0800
    // DWARF: static void OnLevyCounterChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnLevyCounterChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e0810
    // DWARF: static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnDiplomacyPairUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e0830
    // DWARF: static void OnInfluenceChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnInfluenceChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27e0870
    static void PublishInfluenceCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e0950
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerInfluence::EventStream
