#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {

enum class Type : uint { STREAM_TYPE = 964563803, };

} // namespace GameCore::Cache::UnitArchaeology::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitArchaeology_Reflection.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::Cache::Unit::Archaeology::Variants m_kVariants;
};

} // namespace GameCore::Cache::UnitArchaeology::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fd000
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fd070
    static void Process(uint uiID);
    // XP2 declaration 0x27fd0d0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27fd0e0
    static void Clear();
    // XP2 declaration 0x27fce50
    static void Initialize();
    // XP2 declaration 0x27fcf30
    static void Uninitialize();
    // XP2 declaration 0x27fd0f0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27fcf50
    virtual const char * GetName() const;
    // XP2 declaration 0x27fcf60
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27fcea0
    static void RegisterEvents();
    // XP2 declaration 0x27fcf40
    static void UnregisterEvents();
    // XP2 declaration 0x27fd150
    static void OnUnitArchaeologyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27fd160
    static void OnUnitArchaeologyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitArchaeology::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitArchaeology::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitArchaeology::EventStream::Entry>, 768>;
} // namespace GameCore::Cache::UnitArchaeology::EventStream
