#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {

enum class Type : uint { STREAM_TYPE = 739242745, };

} // namespace GameCore::Cache::PlayerInfluence::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerInfluence_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerInfluence::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerInfluence::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e06e0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e0750
    static void Process(uint uiID);
    // XP2 declaration 0x27e07b0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e07c0
    static void Clear();
    // XP2 declaration 0x27e0370
    static void Initialize();
    // XP2 declaration 0x27e0610
    static void Uninitialize();
    // XP2 declaration 0x27e0870
    static void PublishInfluenceCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e0630
    virtual const char * GetName() const;
    // XP2 declaration 0x27e0640
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27e03c0
    static void RegisterEvents();
    // XP2 declaration 0x27e0620
    static void UnregisterEvents();
    // XP2 declaration 0x27e07d0
    static void OnInfluenceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0810
    static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0800
    static void OnLevyCounterChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e0830
    static void OnInfluenceChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e07e0
    static void OnPlayerInfluenceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerInfluence::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerInfluence::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluence::EventStream::Entry>, 6144>;
} // namespace GameCore::Cache::PlayerInfluence::EventStream
