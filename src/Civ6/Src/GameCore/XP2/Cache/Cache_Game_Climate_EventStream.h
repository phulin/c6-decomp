#pragma once

namespace GameCore::Cache::Game::Climate::EventStream {

enum class Command : int { UPDATE = 0, ADD = 1, REMOVE = 2, };

} // namespace GameCore::Cache::Game::Climate::EventStream

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Game::Climate::EventStream {

enum class Type : uint { GAME_CLIMATE_EVENT = static_cast<uint>(-1129745441), GAME_CLIMATE_RESOURCE_CONSUMED = 30713988, GAME_CLIMATE_STORM = 1988864317, GAME_CLIMATE_DROUGHT = 1965328811, GAME_CLIMATE_CARBON_SEQUESTERED = 200534196, GAME_CLIMATE_ONE_OFF = 1158933002, };

} // namespace GameCore::Cache::Game::Climate::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"

namespace GameCore::Cache::Game::Climate::EventStream {

class ClimateEventEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::ClimateEventUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Cache::Game::Climate::EventStream {

class ResourceConsumedEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::ResourceConsumedUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

class StormEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::StormUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

class DroughtEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::DroughtUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

class CarbonSequesteredEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {

class OneOffEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::OneOffUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Game::Climate::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x273d1b0
    static uint Add(uint hEvent, GameCore::Cache::Game::Climate::EventStream::Type eType, GameCore::Cache::Game::Climate::EventStream::Command eCommand, uint uiID, bool bChildObjects);
    // XP2 declaration 0x273d580
    static void Process(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x273d830
    static void Destroy(GameCore::Cache::Game::Climate::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x273d8c0
    static void Clear();
    // XP2 declaration 0x273cbc0
    static void Initialize();
    // XP2 declaration 0x273ce20
    static void Uninitialize();
    // XP2 declaration 0x273ce80
    virtual const char * GetName() const;
    // XP2 declaration 0x273ce90
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x273cc40
    static void RegisterEvents();
    // XP2 declaration 0x273ce70
    static void UnregisterEvents();
    // XP2 declaration 0x273d8e0
    static void OnResourceConsumedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d910
    static void OnClimateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d930
    static void OnStormAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d960
    static void OnStormChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9c0
    static void OnDroughtAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d9f0
    static void OnDroughtRemoved(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d990
    static void OnCarbonSequestered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273da20
    static void OnOneOff(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x273d900
    static void OnClimateCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Game::Climate::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::Climate::EventStream {
using EventClimateEventVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ClimateEventEntry>, 1152>;
} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {
using EventResourceConsumedEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry>, 768>;
} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {
using EventStormEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::StormEntry>, 2176>;
} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {
using EventDroughtEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::DroughtEntry>, 1664>;
} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {
using EventCarbonSequesteredEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::CarbonSequesteredEntry>, 512>;
} // namespace GameCore::Cache::Game::Climate::EventStream

namespace GameCore::Cache::Game::Climate::EventStream {
using EventOneOffEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Climate::EventStream::OneOffEntry>, 1408>;
} // namespace GameCore::Cache::Game::Climate::EventStream
