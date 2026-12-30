#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerTrade::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1408660487), };

} // namespace GameCore::Cache::PlayerTrade::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTrade_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerTrade::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerTrade::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerTrade::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerTrade::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ef150
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ef2a0
    static void Process(uint uiID);
    // XP2 declaration 0x27ef300
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ef310
    static void Clear();
    // XP2 declaration 0x27ef020
    static void Initialize();
    // XP2 declaration 0x27ef130
    static void Uninitialize();
    // XP2 declaration 0x27ef350
    static void PublishTradeCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ef1f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27ef200
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27ef070
    static void RegisterEvents();
    // XP2 declaration 0x27ef140
    static void UnregisterEvents();
    // XP2 declaration 0x27ef320
    static void OnTradeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ef330
    static void OnPlayerTradeCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerTrade::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerTrade::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTrade::EventStream::Entry>, 1280>;
} // namespace GameCore::Cache::PlayerTrade::EventStream
