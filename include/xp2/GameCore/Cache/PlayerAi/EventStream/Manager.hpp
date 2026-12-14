#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerAi::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c66a0
    static void Initialize();
protected:
    // XP2 declaration 0x27c66f0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27c6700
    static void Uninitialize();
protected:
    // XP2 declaration 0x27c6710
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27c6720
    virtual const char * GetName() const;
    // XP2 declaration 0x27c6730
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27c67d0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27c6980
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27c6a30
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27c6a40
    static void Clear();
    // XP2 declaration 0x27c6a50
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27c6ac0
    // DWARF: static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnAiAdvisorUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27c6ad0
    static void OnAiAdvisorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27c6b70
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerAi::EventStream
