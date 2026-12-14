#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitArchaeology::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fce50
    static void Initialize();
protected:
    // XP2 declaration 0x27fcea0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27fcf30
    static void Uninitialize();
protected:
    // XP2 declaration 0x27fcf40
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27fcf50
    virtual const char * GetName() const;
    // XP2 declaration 0x27fcf60
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27fd000
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fd070
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27fd0d0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27fd0e0
    static void Clear();
    // XP2 declaration 0x27fd0f0
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x27fd150
    // DWARF: static void OnUnitArchaeologyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitArchaeologyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27fd160
    static void OnUnitArchaeologyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27fd200
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitArchaeology::EventStream
