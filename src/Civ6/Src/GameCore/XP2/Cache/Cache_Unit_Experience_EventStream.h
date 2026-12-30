#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitExperience::EventStream {

enum class Type : uint { STREAM_TYPE = 481715016, };

} // namespace GameCore::Cache::UnitExperience::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::UnitExperience::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::Unit::Experience::Values m_kValues;
};

} // namespace GameCore::Cache::UnitExperience::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitExperience::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28018c0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2801930
    static void Process(uint uiID);
    // XP2 declaration 0x2801990
    static void Destroy(uint uiID);
    // XP2 declaration 0x28019a0
    static void Clear();
    // XP2 declaration 0x28016e0
    static void Initialize();
    // XP2 declaration 0x28017f0
    static void Uninitialize();
    // XP2 declaration 0x28019b0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2801810
    virtual const char * GetName() const;
    // XP2 declaration 0x2801820
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2801730
    static void RegisterEvents();
    // XP2 declaration 0x2801800
    static void UnregisterEvents();
    // XP2 declaration 0x2801a10
    static void OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2801a20
    static void OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitExperience::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitExperience::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitExperience::EventStream::Entry>, 1152>;
} // namespace GameCore::Cache::UnitExperience::EventStream
