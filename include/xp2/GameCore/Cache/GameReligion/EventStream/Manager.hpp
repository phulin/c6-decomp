#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameReligion::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27684e0
    static void Initialize();
protected:
    // XP2 declaration 0x2768530
    static void RegisterEvents();
public:
    // XP2 declaration 0x27685f0
    static void Uninitialize();
protected:
    // XP2 declaration 0x2768600
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2768610
    virtual const char * GetName() const;
    // XP2 declaration 0x2768620
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27686c0
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2768700
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2768760
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2768770
    static void Clear();
protected:
    // XP2 declaration 0x2768780
    // DWARF: static void OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnReligionChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27687e0
    static void OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2768880
    Manager();
};

} // namespace xp2::GameCore::Cache::GameReligion::EventStream
