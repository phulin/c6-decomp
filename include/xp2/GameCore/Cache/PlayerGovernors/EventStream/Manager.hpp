#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerGovernors::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d8e70
    static void Initialize();
protected:
    // XP2 declaration 0x27d8ec0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27d9030
    static void Uninitialize();
protected:
    // XP2 declaration 0x27d9040
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27d9050
    virtual const char * GetName() const;
    // XP2 declaration 0x27d9060
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27d9100
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d91a0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27d9200
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27d9210
    static void Clear();
protected:
    // XP2 declaration 0x27d9220
    // DWARF: static void OnGovernorAppointed(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorAppointed(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d9230
    static void OnPlayerGovernorsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27d9250
    // DWARF: static void OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorAssigned(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d9260
    // DWARF: static void OnGovernorPointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorPointsChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d9270
    // DWARF: static void OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d9280
    // DWARF: static void OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorPromoted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27d9290
    // DWARF: static void OnGovernorEjected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernorEjected(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27d92a0
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d9380
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerGovernors::EventStream
