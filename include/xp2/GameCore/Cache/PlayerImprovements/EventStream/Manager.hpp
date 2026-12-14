#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerImprovements::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27dcb00
    static void Initialize();
protected:
    // XP2 declaration 0x27dcb50
    static void RegisterEvents();
public:
    // XP2 declaration 0x27dcbd0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27dcbe0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27dcbf0
    virtual const char * GetName() const;
    // XP2 declaration 0x27dcc00
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27dcca0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dcd30
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27dcd90
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27dcda0
    static void Clear();
protected:
    // XP2 declaration 0x27dcdb0
    // DWARF: static void OnImprovementOwnershipChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnImprovementOwnershipChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27dcdc0
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27dcde0
    // DWARF: static void OnImprovementAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnImprovementAddedToMap(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27dcdf0
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27dced0
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerImprovements::EventStream
