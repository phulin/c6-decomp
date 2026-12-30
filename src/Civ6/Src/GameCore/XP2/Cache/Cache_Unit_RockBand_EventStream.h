#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitRockBand::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-775117060), };

} // namespace GameCore::Cache::UnitRockBand::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"

namespace GameCore::Cache::UnitRockBand::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::UnitRockBand::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitRockBand::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitRockBand::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28083a0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2808410
    static void Process(uint uiID);
    // XP2 declaration 0x2808470
    static void Destroy(uint uiID);
    // XP2 declaration 0x2808480
    static void Clear();
    // XP2 declaration 0x28081c0
    static void Initialize();
    // XP2 declaration 0x28082d0
    static void Uninitialize();
    // XP2 declaration 0x2808490
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x28082f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2808300
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2808210
    static void RegisterEvents();
    // XP2 declaration 0x28082e0
    static void UnregisterEvents();
    // XP2 declaration 0x28084f0
    static void OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2808500
    static void OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitRockBand::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitRockBand::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>;
} // namespace GameCore::Cache::UnitRockBand::EventStream
