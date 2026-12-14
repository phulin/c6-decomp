#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2803560
    static void Initialize();
protected:
    // XP2 declaration 0x28035b0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2803600
    static void Uninitialize();
protected:
    // XP2 declaration 0x2803610
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2803620
    virtual const char * GetName() const;
    // XP2 declaration 0x2803630
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x28036d0
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2803740
    static void Process(unsigned int uiID);
    // XP2 declaration 0x28037a0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x28037b0
    static void Clear();
    // XP2 declaration 0x28037c0
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x2803820
    // DWARF: static void OnUnitGreatPersonChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitGreatPersonChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2803830
    static void OnUnitGreatPersonCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x28038d0
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream
