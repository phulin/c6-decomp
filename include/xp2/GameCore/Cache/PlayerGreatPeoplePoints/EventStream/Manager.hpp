#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27db030
    static void Initialize();
protected:
    // XP2 declaration 0x27db080
    static void RegisterEvents();
public:
    // XP2 declaration 0x27db0d0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27db0e0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27db0f0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27db150
    virtual const char * GetName() const;
    // XP2 declaration 0x27db160
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27db200
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27db260
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27db270
    static void Clear();
protected:
    // XP2 declaration 0x27db280
    // DWARF: static void OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGreatPeoplePointsChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27db290
    static void OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27db2b0
    static void PublishGreatPeoplePointsCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27db390
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerGreatPeoplePoints::EventStream
