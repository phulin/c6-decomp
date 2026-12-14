#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerWMDs::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f6380
    static void Initialize();
protected:
    // XP2 declaration 0x27f63d0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27f6420
    static void Uninitialize();
protected:
    // XP2 declaration 0x27f6430
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27f6440
    virtual const char * GetName() const;
    // XP2 declaration 0x27f6450
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27f64f0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6580
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27f65e0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27f65f0
    static void Clear();
protected:
    // XP2 declaration 0x27f6600
    // DWARF: static void OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnWMDCountChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27f6610
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27f6630
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f6710
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerWMDs::EventStream
