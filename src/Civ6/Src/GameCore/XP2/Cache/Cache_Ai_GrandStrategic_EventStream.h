#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-2025896060), };

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::GrandStrategic::Values m_kValues;
};

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2706b50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x2706be0
    static void Process(uint uiID);
    // XP2 declaration 0x2706c40
    static void Destroy(uint uiID);
    // XP2 declaration 0x2706c50
    static void Clear();
    // XP2 declaration 0x27069a0
    static void Initialize();
    // XP2 declaration 0x2706a80
    static void Uninitialize();
    // XP2 declaration 0x2706aa0
    virtual const char * GetName() const;
    // XP2 declaration 0x2706ab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2706c90
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27069f0
    static void RegisterEvents();
    // XP2 declaration 0x2706a90
    static void UnregisterEvents();
    // XP2 declaration 0x2706c60
    static void OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2706c70
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    Manager();
};

// Linux XP2 RVA 0x2706d80
 inline Manager::Manager() = default;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::AiGrandStrategic::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::AiGrandStrategic::EventStream::Entry>, 2688>;
} // namespace GameCore::Cache::AiGrandStrategic::EventStream
