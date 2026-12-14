#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerTrade::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ef020
    static void Initialize();
protected:
    // XP2 declaration 0x27ef070
    static void RegisterEvents();
public:
    // XP2 declaration 0x27ef130
    static void Uninitialize();
protected:
    // XP2 declaration 0x27ef140
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27ef150
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ef1f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27ef200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27ef2a0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27ef300
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27ef310
    static void Clear();
protected:
    // XP2 declaration 0x27ef320
    // DWARF: static void OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnTradeChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27ef330
    static void OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27ef350
    static void PublishTradeCacheUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ef430
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerTrade::EventStream
