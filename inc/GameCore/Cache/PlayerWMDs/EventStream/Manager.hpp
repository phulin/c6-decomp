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

namespace GameCore::Cache::PlayerWMDs::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f64f0
    static uint Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6580
    static void Process(uint uiID);
    // XP2 declaration 0x27f65e0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27f65f0
    static void Clear();
    // XP2 declaration 0x27f6380
    static void Initialize();
    // XP2 declaration 0x27f6420
    static void Uninitialize();
    // XP2 declaration 0x27f6630
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f6440
    virtual const char * GetName() const;
    // XP2 declaration 0x27f6450
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27f63d0
    static void RegisterEvents();
    // XP2 declaration 0x27f6430
    static void UnregisterEvents();
    // XP2 declaration 0x27f6600
    static void OnWMDCountChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f6610
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream
