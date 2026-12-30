#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Emergency::EventStream {

enum class Type : uint { EMERGENCY_INSTANCE = static_cast<uint>(-524931893), EMERGENCY_MANAGER = 346174108, };

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

class InstanceEntry {
};

} // namespace GameCore::Cache::Emergency::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"

namespace GameCore::Cache::Emergency::EventStream {

class ManagerEntry {
public:
    GameCore::Cache::Emergency::Manager::Values m_kVariants;
};

} // namespace GameCore::Cache::Emergency::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Emergency::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2728cc0
    static uint Add(const GameCore::Emergency::Instance * pkInstance, bool bChildObjects);
    // XP2 declaration 0x2728cf0
    static uint AddManager(bool bChildObjects);
    // XP2 declaration 0x2728d70
    static void Process(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2728e00
    static void Destroy(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x2728e30
    static void Clear();
    // XP2 declaration 0x2728870
    static void Initialize();
    // XP2 declaration 0x2728b60
    static void Uninitialize();
    // XP2 declaration 0x2728b90
    virtual const char * GetName() const;
    // XP2 declaration 0x2728ba0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2728ec0
    static void PublishInstanceCacheUpdate(uint hEvent, uint uiInstanceID);
    // XP2 declaration 0x2728ed0
    static void PublishManagerCacheUpdate(uint hEvent);
protected:
    // XP2 declaration 0x27288d0
    static void RegisterEvents();
    // XP2 declaration 0x2728b80
    static void UnregisterEvents();
    // XP2 declaration 0x2728e50
    static void OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e70
    static void OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e80
    static void OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e90
    static void OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728f20
    static void OnEmergencyCompleteParticipants(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728ea0
    static void OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728eb0
    static void OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2728e60
    static void OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Emergency::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {
using EventInstanceEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384>;
} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {
using EventManagerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024>;
} // namespace GameCore::Cache::Emergency::EventStream
