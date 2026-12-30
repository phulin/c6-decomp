#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::CityCitizens::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-2020670545), };

} // namespace GameCore::Cache::CityCitizens::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::CityCitizens::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::City::Citizens::Values m_kValues;
};

} // namespace GameCore::Cache::CityCitizens::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::CityCitizens::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2710920
    static uint Add(const GameCore::City::Instance * pkCity, bool bChildObjects);
    // XP2 declaration 0x2710990
    static void Process(uint uiID);
    // XP2 declaration 0x27109f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x2710a00
    static void Clear();
    // XP2 declaration 0x2710a90
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2710770
    static void Initialize();
    // XP2 declaration 0x2710850
    static void Uninitialize();
    // XP2 declaration 0x2710870
    virtual const char * GetName() const;
    // XP2 declaration 0x2710880
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27107c0
    static void RegisterEvents();
    // XP2 declaration 0x2710860
    static void UnregisterEvents();
    // XP2 declaration 0x2710a10
    static void OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2710a70
    static void OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::CityCitizens::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::CityCitizens::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::CityCitizens::EventStream::Entry>, 1920>;
} // namespace GameCore::Cache::CityCitizens::EventStream
