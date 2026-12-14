#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitAbility::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fb280
    static void Initialize();
protected:
    // XP2 declaration 0x27fb2d0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27fb360
    static void Uninitialize();
protected:
    // XP2 declaration 0x27fb370
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27fb380
    virtual const char * GetName() const;
    // XP2 declaration 0x27fb390
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27fb430
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fb490
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27fb4f0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27fb500
    static void Clear();
    // XP2 declaration 0x27fb510
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x27fb570
    // DWARF: static void OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitAbilityChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27fb580
    static void OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27fb620
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitAbility::EventStream
