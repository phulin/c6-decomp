#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitExperience::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28016e0
    static void Initialize();
protected:
    // XP2 declaration 0x2801730
    static void RegisterEvents();
public:
    // XP2 declaration 0x28017f0
    static void Uninitialize();
protected:
    // XP2 declaration 0x2801800
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2801810
    virtual const char * GetName() const;
    // XP2 declaration 0x2801820
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x28018c0
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2801930
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2801990
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x28019a0
    static void Clear();
    // XP2 declaration 0x28019b0
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x2801a10
    // DWARF: static void OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitExperienceChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2801a20
    static void OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2801ac0
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitExperience::EventStream
