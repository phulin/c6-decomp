#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::UnitTrade::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2809d00
    static void Initialize();
protected:
    // XP2 declaration 0x2809d50
    static void RegisterEvents();
public:
    // XP2 declaration 0x2809da0
    static void Uninitialize();
protected:
    // XP2 declaration 0x2809db0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2809dc0
    virtual const char * GetName() const;
    // XP2 declaration 0x2809dd0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2809e70
    static unsigned int Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2809ee0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2809f40
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2809f50
    static void Clear();
    // XP2 declaration 0x2809f60
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
protected:
    // XP2 declaration 0x2809fc0
    // DWARF: static void OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnUnitTradeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2809fd0
    static void OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x280a070
    Manager();
};

} // namespace xp2::GameCore::Cache::UnitTrade::EventStream
