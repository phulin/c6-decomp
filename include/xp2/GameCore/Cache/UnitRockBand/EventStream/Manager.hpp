#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitRockBand::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28081c0
    static void Initialize();
protected:
    // XP2 declaration 0x2808210
    static void RegisterEvents();
public:
    // XP2 declaration 0x28082d0
    static void Uninitialize();
protected:
    // XP2 declaration 0x28082e0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x28082f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2808300
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x28083a0
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2808410
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2808470
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2808480
    static void Clear();
    // XP2 declaration 0x2808490
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x28084f0
    // DWARF: static void OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitRockBandChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2808500
    static void OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x28085a0
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitRockBand::EventStream
