#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1370911900), };

} // namespace GameCore::Cache::GameGreatPeople::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {

class Entry {
public:
    GameCore::Cache::Game::GreatPeople::Values m_kValues;
};

} // namespace GameCore::Cache::GameGreatPeople::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27592a0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x27592e0
    static void Process(uint uiID);
    // XP2 declaration 0x2759340
    static void Destroy(uint uiID);
    // XP2 declaration 0x2759350
    static void Clear();
    // XP2 declaration 0x2759130
    static void Initialize();
    // XP2 declaration 0x27591d0
    static void Uninitialize();
    // XP2 declaration 0x27591f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2759200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2759180
    static void RegisterEvents();
    // XP2 declaration 0x27591e0
    static void UnregisterEvents();
    // XP2 declaration 0x2759360
    static void OnGreatPeopleTimelineChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27593c0
    static void OnGameGreatPeopleCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameGreatPeople::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameGreatPeople::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameGreatPeople::EventStream::Entry>, 1280>;
} // namespace GameCore::Cache::GameGreatPeople::EventStream
