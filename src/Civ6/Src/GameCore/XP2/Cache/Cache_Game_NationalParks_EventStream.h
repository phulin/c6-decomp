#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::GameNationalParks::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1185378632), };

} // namespace GameCore::Cache::GameNationalParks::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"

namespace GameCore::Cache::GameNationalParks::EventStream {

class Entry {
public:
    GameCore::Cache::Game::NationalParks::Values m_kValues;
};

} // namespace GameCore::Cache::GameNationalParks::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameNationalParks::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27654d0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2765510
    static void Process(uint uiID);
    // XP2 declaration 0x2765570
    static void Destroy(uint uiID);
    // XP2 declaration 0x2765580
    static void Clear();
    // XP2 declaration 0x2765320
    static void Initialize();
    // XP2 declaration 0x2765400
    static void Uninitialize();
    // XP2 declaration 0x2765420
    virtual const char * GetName() const;
    // XP2 declaration 0x2765430
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2765370
    static void RegisterEvents();
    // XP2 declaration 0x2765410
    static void UnregisterEvents();
    // XP2 declaration 0x2765590
    static void OnNationalParksChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27655f0
    static void OnGameNationalParksCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameNationalParks::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameNationalParks::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameNationalParks::EventStream::Entry>, 768>;
} // namespace GameCore::Cache::GameNationalParks::EventStream
