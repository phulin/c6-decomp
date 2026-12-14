#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::ObjectPairing::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c4bc0
    static void Initialize();
protected:
    // XP2 declaration 0x27c4c10
    static void RegisterEvents();
public:
    // XP2 declaration 0x27c4c60
    static void Uninitialize();
protected:
    // XP2 declaration 0x27c4c70
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27c4c80
    virtual const char * GetName() const;
    // XP2 declaration 0x27c4c90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27c4d30
    static unsigned int Add(unsigned int eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4da0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27c4e00
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27c4e10
    static void Clear();
protected:
    // XP2 declaration 0x27c4e20
    // DWARF: static void OnObjectPairingEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnObjectPairingEvent(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27c4ed0
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27c4ef0
    static void Publish(unsigned int hEvent, unsigned int eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
public:
    // XP2 declaration 0x27c4fe0
    Manager();
};

} // namespace xp2::GameCore::Cache::ObjectPairing::EventStream
