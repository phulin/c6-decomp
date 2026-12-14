#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameGreatPeople::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2759130
    static void Initialize();
protected:
    // XP2 declaration 0x2759180
    static void RegisterEvents();
public:
    // XP2 declaration 0x27591d0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27591e0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27591f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2759200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27592a0
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x27592e0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2759340
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2759350
    static void Clear();
protected:
    // XP2 declaration 0x2759360
    // DWARF: static void OnGreatPeopleTimelineChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGreatPeopleTimelineChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27593c0
    static void OnGameGreatPeopleCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2759460
    Manager();
};

} // namespace xp2::GameCore::Cache::GameGreatPeople::EventStream
