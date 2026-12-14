#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerResources::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e8970
    static void Initialize();
protected:
    // XP2 declaration 0x27e89c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27e8b00
    static void Uninitialize();
protected:
    // XP2 declaration 0x27e8b10
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27e8b20
    virtual const char * GetName() const;
    // XP2 declaration 0x27e8b30
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27e8bd0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e8c30
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27e8c90
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27e8ca0
    static void Clear();
protected:
    // XP2 declaration 0x27e8cb0
    // DWARF: static void OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerResourceChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e8cc0
    static void OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27e8ce0
    // DWARF: static void OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCityProductionChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27e8d00
    // DWARF: static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGreatPersonActivated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27e8d50
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e8e30
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerResources::EventStream
