#pragma once

#include <memory>
#include <vector>

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerTechs::EventStream {

enum class Type : uint { STREAM_TYPE = 975358700, };

} // namespace GameCore::Cache::PlayerTechs::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::PlayerTechs::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Techs::Values m_kValues;
    std::vector<int, std::allocator<int> > m_TurnsLeftForTech;
};

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerTechs::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27ed410
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27ed4a0
    static void Process(uint uiID);
    // XP2 declaration 0x27ed500
    static void Destroy(uint uiID);
    // XP2 declaration 0x27ed510
    static void Clear();
    // XP2 declaration 0x27ecd90
    static void Initialize();
    // XP2 declaration 0x27ed340
    static void Uninitialize();
    // XP2 declaration 0x27ed650
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ed360
    virtual const char * GetName() const;
    // XP2 declaration 0x27ed370
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27ecde0
    static void RegisterEvents();
    // XP2 declaration 0x27ed350
    static void UnregisterEvents();
    // XP2 declaration 0x27ed520
    static void OnResearchYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed550
    static void OnResearchChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed560
    static void OnResearchQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed570
    static void OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed580
    static void OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed5c0
    static void OnResearchYieldChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed610
    static void OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27ed530
    static void OnPlayerTechCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerTechs::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerTechs::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerTechs::EventStream::Entry>, 4736>;
} // namespace GameCore::Cache::PlayerTechs::EventStream
