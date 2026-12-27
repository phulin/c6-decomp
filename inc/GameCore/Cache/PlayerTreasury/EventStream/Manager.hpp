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

namespace GameCore::Cache::PlayerTreasury::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27f1780
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27f1850
    static void Process(uint uiID);
    // XP2 declaration 0x27f18b0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27f18c0
    static void Clear();
    // XP2 declaration 0x27f10e0
    static void Initialize();
    // XP2 declaration 0x27f16b0
    static void Uninitialize();
    // XP2 declaration 0x27f1a20
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27f16d0
    virtual const char * GetName() const;
    // XP2 declaration 0x27f16e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27f1130
    static void RegisterEvents();
    // XP2 declaration 0x27f16c0
    static void UnregisterEvents();
    // XP2 declaration 0x27f18d0
    static void OnTreasuryChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1910
    static void OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27f1930
    static void OnTreasuryChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1980
    static void OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f1970
    static void OnTreasuryChangedByWMD(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27f19e0
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
};

} // namespace GameCore::Cache::PlayerTreasury::EventStream
