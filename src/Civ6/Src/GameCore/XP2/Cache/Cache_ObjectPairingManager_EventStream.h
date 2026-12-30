#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::ObjectPairing::EventStream {

enum class Type : uint { STREAM_TYPE = 1710853064, };

} // namespace GameCore::Cache::ObjectPairing::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Cache::ObjectPairing::EventStream {

class Entry {
public:
    uint eType;
    GameCore::Player::ComponentID m_kParent;
    GameCore::Player::ComponentID m_kChild;
};

} // namespace GameCore::Cache::ObjectPairing::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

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

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::ObjectPairing::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640>;
} // namespace GameCore::Cache::ObjectPairing::EventStream
