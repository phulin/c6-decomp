#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::UnitTrade::EventStream {

enum class Type : uint { STREAM_TYPE = 115661467, };

} // namespace GameCore::Cache::UnitTrade::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitTrade_Reflection.h"

namespace GameCore::Cache::UnitTrade::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_id;
    GameCore::UnitTrade::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitTrade::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::UnitTrade::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2809e70
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2809ee0
    static void Process(uint uiID);
    // XP2 declaration 0x2809f40
    static void Destroy(uint uiID);
    // XP2 declaration 0x2809f50
    static void Clear();
    // XP2 declaration 0x2809d00
    static void Initialize();
    // XP2 declaration 0x2809da0
    static void Uninitialize();
    // XP2 declaration 0x2809f60
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2809dc0
    virtual const char * GetName() const;
    // XP2 declaration 0x2809dd0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2809d50
    static void RegisterEvents();
    // XP2 declaration 0x2809db0
    static void UnregisterEvents();
    // XP2 declaration 0x2809fc0
    static void OnUnitTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2809fd0
    static void OnUnitTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitTrade::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::UnitTrade::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitTrade::EventStream::Entry>, 640>;
} // namespace GameCore::Cache::UnitTrade::EventStream
