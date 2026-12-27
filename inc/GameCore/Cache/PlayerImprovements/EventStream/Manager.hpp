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

namespace GameCore::Cache::PlayerImprovements::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27dcca0
    static uint Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dcd30
    static void Process(uint uiID);
    // XP2 declaration 0x27dcd90
    static void Destroy(uint uiID);
    // XP2 declaration 0x27dcda0
    static void Clear();
    // XP2 declaration 0x27dcb00
    static void Initialize();
    // XP2 declaration 0x27dcbd0
    static void Uninitialize();
    // XP2 declaration 0x27dcdf0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27dcbf0
    virtual const char * GetName() const;
    // XP2 declaration 0x27dcc00
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27dcb50
    static void RegisterEvents();
    // XP2 declaration 0x27dcbe0
    static void UnregisterEvents();
    // XP2 declaration 0x27dcdb0
    static void OnImprovementOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27dcde0
    static void OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27dcdc0
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerImprovements::EventStream
