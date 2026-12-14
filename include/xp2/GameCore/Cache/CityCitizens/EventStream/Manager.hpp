#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::CityCitizens::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2710770
    static void Initialize();
protected:
    // XP2 declaration 0x27107c0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2710850
    static void Uninitialize();
protected:
    // XP2 declaration 0x2710860
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2710870
    virtual const char * GetName() const;
    // XP2 declaration 0x2710880
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2710920
    static unsigned int Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x2710990
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27109f0
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2710a00
    static void Clear();
protected:
    // XP2 declaration 0x2710a10
    // DWARF: static void OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFocusChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2710a70
    static void OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2710a90
    static void PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2710b70
    Manager();
};

} // namespace xp2::GameCore::Cache::CityCitizens::EventStream
