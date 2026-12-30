#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-656270002), };

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerGreatPeoplePoints_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27db0f0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27db200
    static void Process(uint uiID);
    // XP2 declaration 0x27db260
    static void Destroy(uint uiID);
    // XP2 declaration 0x27db270
    static void Clear();
    // XP2 declaration 0x27db030
    static void Initialize();
    // XP2 declaration 0x27db0d0
    static void Uninitialize();
    // XP2 declaration 0x27db2b0
    static void PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27db150
    virtual const char * GetName() const;
    // XP2 declaration 0x27db160
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27db080
    static void RegisterEvents();
    // XP2 declaration 0x27db0e0
    static void UnregisterEvents();
    // XP2 declaration 0x27db280
    static void OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27db290
    static void OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>;
} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream
