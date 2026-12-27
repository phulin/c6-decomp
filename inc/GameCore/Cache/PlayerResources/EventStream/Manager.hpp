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

namespace GameCore::Cache::PlayerResources::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e8bd0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e8c30
    static void Process(uint uiID);
    // XP2 declaration 0x27e8c90
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e8ca0
    static void Clear();
    // XP2 declaration 0x27e8970
    static void Initialize();
    // XP2 declaration 0x27e8b00
    static void Uninitialize();
    // XP2 declaration 0x27e8d50
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e8b20
    virtual const char * GetName() const;
    // XP2 declaration 0x27e8b30
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27e8cb0
    static void OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8ce0
    static void OnCityProductionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8d00
    static void OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e8cc0
    static void OnPlayerResourceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27e89c0
    static void RegisterEvents();
    // XP2 declaration 0x27e8b10
    static void UnregisterEvents();
};

} // namespace GameCore::Cache::PlayerResources::EventStream
