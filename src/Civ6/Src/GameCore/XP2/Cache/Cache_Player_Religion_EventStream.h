#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerReligion::EventStream {

enum class Type : uint { STREAM_TYPE = 140610790, };

} // namespace GameCore::Cache::PlayerReligion::EventStream

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerReligion_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerReligion::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerReligion::Reflection::Variants1 m_kVariants;
    GameAttribute m_FaithYield;
};

} // namespace GameCore::Cache::PlayerReligion::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerReligion::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27e61f0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27e6290
    static void Process(uint uiID);
    // XP2 declaration 0x27e62f0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27e6300
    static void Clear();
    // XP2 declaration 0x27e5b20
    static void Initialize();
    // XP2 declaration 0x27e6120
    static void Uninitialize();
    // XP2 declaration 0x27e6460
    static void PublishReligionCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27e6140
    virtual const char * GetName() const;
    // XP2 declaration 0x27e6150
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27e5b70
    static void RegisterEvents();
    // XP2 declaration 0x27e6130
    static void UnregisterEvents();
    // XP2 declaration 0x27e6310
    static void OnFaithChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e63d0
    static void OnFaithChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6390
    static void OnFaithChangedByUnit(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6420
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6370
    static void OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27e6350
    static void OnPlayerReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerReligion::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerReligion::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerReligion::EventStream::Entry>, 2688>;
} // namespace GameCore::Cache::PlayerReligion::EventStream
