#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Player::EventStream {

enum class Type : uint { PLAYER = static_cast<uint>(-1759624676), PLAYER_MANAGER = 1987132776, PLAYER_INITIALIZATION = static_cast<uint>(-249642395), };

} // namespace GameCore::Cache::Player::EventStream

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player::EventStream {

class PlayerEntry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Player::Reflection::Variants1 m_kVariants;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

class PlayerManagerEntry {
public:
    GameCore::PlayerTypes m_eLocalPlayer;
    GameCore::PlayerTypes m_eLocalObserver;
};

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

class PlayerInitializationEntry {
public:
    GameCore::PlayerTypes m_ePlayer;
    bool m_bState;
};

} // namespace GameCore::Cache::Player::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Player::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27d2520
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27d25e0
    static uint AddManager(bool bChildObjects);
    // XP2 declaration 0x27d2630
    static uint AddInitialization(GameCore::PlayerTypes ePlayer, bool bState, bool bChildObjects);
    // XP2 declaration 0x27d2670
    static void Process(GameCore::Cache::Player::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27d2770
    static void Destroy(GameCore::Cache::Player::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27d27b0
    static void Clear();
    // XP2 declaration 0x27d1e90
    static void Initialize();
    // XP2 declaration 0x27d2330
    static void Uninitialize();
    // XP2 declaration 0x27d2a90
    static void PublishCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27d2b00
    static void PublishManagerCacheUpdate(uint hEvent);
    // XP2 declaration 0x27d2b50
    static void PublishInitializationCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer, bool bState);
    // XP2 declaration 0x27d2370
    virtual const char * GetName() const;
    // XP2 declaration 0x27d2380
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27d1f00
    static void RegisterEvents();
    // XP2 declaration 0x27d2360
    static void UnregisterEvents();
    // XP2 declaration 0x27d27e0
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2850
    static void OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2870
    static void OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2890
    static void OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28a0
    static void OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28b0
    static void OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28d0
    static void OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28e0
    static void OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d28f0
    static void OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2930
    static void OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2940
    static void OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2960
    static void OnPlayerAliveChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29b0
    static void OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29c0
    static void OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d29d0
    static void OnPlayerPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2a00
    static void OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2a10
    static void OnTeamVictorious(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27d2840
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Player::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Player::EventStream {
using EventPlayerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944>;
} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {
using EventPlayerManagerEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384>;
} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {
using EventPlayerInitializationEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384>;
} // namespace GameCore::Cache::Player::EventStream
