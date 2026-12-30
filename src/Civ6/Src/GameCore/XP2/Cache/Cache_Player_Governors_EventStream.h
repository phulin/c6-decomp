#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerGovernors::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1420278892), };

} // namespace GameCore::Cache::PlayerGovernors::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerGovernors::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Governors::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerGovernors::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerGovernors::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d9100
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d91a0
    static void Process(uint uiID);
    // XP2 declaration 0x27d9200
    static void Destroy(uint uiID);
    // XP2 declaration 0x27d9210
    static void Clear();
    // XP2 declaration 0x27d8e70
    static void Initialize();
    // XP2 declaration 0x27d9030
    static void Uninitialize();
    // XP2 declaration 0x27d92a0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d9050
    virtual const char * GetName() const;
    // XP2 declaration 0x27d9060
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27d8ec0
    static void RegisterEvents();
    // XP2 declaration 0x27d9040
    static void UnregisterEvents();
    // XP2 declaration 0x27d9220
    static void OnGovernorAppointed(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9250
    static void OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9260
    static void OnGovernorPointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9270
    static void OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9280
    static void OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9290
    static void OnGovernorEjected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d9230
    static void OnPlayerGovernorsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerGovernors::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerGovernors::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGovernors::EventStream::Entry>, 1152>;
} // namespace GameCore::Cache::PlayerGovernors::EventStream
