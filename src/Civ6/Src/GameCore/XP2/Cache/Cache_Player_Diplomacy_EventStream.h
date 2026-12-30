#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

enum class Type : uint { STREAM_TYPE = 590481917, };

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Diplomacy::Values m_kValues;
    GameCore::Cache::AI::Diplomatic::Values m_kAIValues;
};

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27cf7a0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27cf860
    static void Process(uint uiID);
    // XP2 declaration 0x27cf8e0
    static void Destroy(uint uiID);
    // XP2 declaration 0x27cf8f0
    static void Clear();
    // XP2 declaration 0x27cf400
    static void Initialize();
    // XP2 declaration 0x27cf6d0
    static void Uninitialize();
    // XP2 declaration 0x27cf9c0
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27cf6f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27cf700
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27cf450
    static void RegisterEvents();
    // XP2 declaration 0x27cf6e0
    static void UnregisterEvents();
    // XP2 declaration 0x27cf900
    static void OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf930
    static void OnDiplomacyPairUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf960
    static void OnAllPlayerDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cfa50
    static void OnDiplomacySessionUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf950
    static void OnDiplomacyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27cf910
    static void OnPlayerDiplomacyCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerDiplomacy::EventStream::Entry>, 71168>;
} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
