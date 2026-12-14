#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::AiGrandStrategic::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27069a0
    static void Initialize();
protected:
    // XP2 declaration 0x27069f0
    static void RegisterEvents();
public:
    // XP2 declaration 0x2706a80
    static void Uninitialize();
protected:
    // XP2 declaration 0x2706a90
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2706aa0
    virtual const char * GetName() const;
    // XP2 declaration 0x2706ab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2706b50
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x2706be0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2706c40
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2706c50
    static void Clear();
protected:
    // XP2 declaration 0x2706c60
    // DWARF: static void OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnAiUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2706c70
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2706c90
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2706d80
    Manager();
};

} // namespace xp2::GameCore::Cache::AiGrandStrategic::EventStream
