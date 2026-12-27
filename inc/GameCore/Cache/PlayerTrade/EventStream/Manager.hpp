#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ef150
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ef2a0
    static void Process(uint uiID);
    // XP2 declaration 0x27ef300
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ef310
    static void Clear();
    // XP2 declaration 0x27ef020
    static void Initialize();
    // XP2 declaration 0x27ef130
    static void Uninitialize();
    // XP2 declaration 0x27ef350
    static void PublishTradeCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ef1f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27ef200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27ef070
    static void RegisterEvents();
    // XP2 declaration 0x27ef140
    static void UnregisterEvents();
    // XP2 declaration 0x27ef320
    static void OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ef330
    static void OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerTrade::EventStream
