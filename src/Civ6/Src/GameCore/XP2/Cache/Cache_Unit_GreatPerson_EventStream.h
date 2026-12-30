#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

enum class Type : uint { STREAM_TYPE = 2133063214, };

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_id;
    GameCore::UnitGreatPerson::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28036d0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2803740
    static void Process(uint uiID);
    // XP2 declaration 0x28037a0
    static void Destroy(uint uiID);
    // XP2 declaration 0x28037b0
    static void Clear();
    // XP2 declaration 0x2803560
    static void Initialize();
    // XP2 declaration 0x2803600
    static void Uninitialize();
    // XP2 declaration 0x28037c0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2803620
    virtual const char * GetName() const;
    // XP2 declaration 0x2803630
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x28035b0
    static void RegisterEvents();
    // XP2 declaration 0x2803610
    static void UnregisterEvents();
    // XP2 declaration 0x2803820
    static void OnUnitGreatPersonChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2803830
    static void OnUnitGreatPersonCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitGreatPerson::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitGreatPerson::EventStream::Entry>, 896>;
} // namespace GameCore::Cache::UnitGreatPerson::EventStream
