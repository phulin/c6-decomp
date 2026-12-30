#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitAbility::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-230869945), };

} // namespace GameCore::Cache::UnitAbility::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitAbility_Reflection.h"

namespace GameCore::Cache::UnitAbility::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    uint m_id;
    GameCore::UnitAbility::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitAbility::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitAbility::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27fb430
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x27fb490
    static void Process(uint uiID);
    // XP2 declaration 0x27fb4f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27fb500
    static void Clear();
    // XP2 declaration 0x27fb280
    static void Initialize();
    // XP2 declaration 0x27fb360
    static void Uninitialize();
    // XP2 declaration 0x27fb510
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x27fb380
    virtual const char * GetName() const;
    // XP2 declaration 0x27fb390
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27fb2d0
    static void RegisterEvents();
    // XP2 declaration 0x27fb370
    static void UnregisterEvents();
    // XP2 declaration 0x27fb570
    static void OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27fb580
    static void OnUnitAbilityCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitAbility::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitAbility::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitAbility::EventStream::Entry>, 768>;
} // namespace GameCore::Cache::UnitAbility::EventStream
