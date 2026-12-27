#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c4d30
    static uint Add(uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4da0
    static void Process(uint uiID);
    // XP2 declaration 0x27c4e00
    static void Destroy(uint uiID);
    // XP2 declaration 0x27c4e10
    static void Clear();
    // XP2 declaration 0x27c4bc0
    static void Initialize();
    // XP2 declaration 0x27c4c60
    static void Uninitialize();
    // XP2 declaration 0x27c4c80
    virtual const char * GetName() const;
    // XP2 declaration 0x27c4c90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27c4c10
    static void RegisterEvents();
    // XP2 declaration 0x27c4c70
    static void UnregisterEvents();
    // XP2 declaration 0x27c4ef0
    static void Publish(uint hEvent, uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4e20
    static void OnObjectPairingEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27c4ed0
    static void OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::ObjectPairing::EventStream
