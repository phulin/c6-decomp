#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerAi::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1392597862), };

} // namespace GameCore::Cache::PlayerAi::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::PlayerAi::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::GrandStrategic::Values m_kStrategicValues;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_kCityIds;
    ::Types::Vector<GameCore::Cache::AI::CityBuild::Values, ::Types::LinearAlloc::Default<1, 0> > m_kCityValues;
};

} // namespace GameCore::Cache::PlayerAi::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::PlayerAi::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c67d0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27c6980
    static void Process(uint uiID);
    // XP2 declaration 0x27c6a30
    static void Destroy(uint uiID);
    // XP2 declaration 0x27c6a40
    static void Clear();
    // XP2 declaration 0x27c66a0
    static void Initialize();
    // XP2 declaration 0x27c6700
    static void Uninitialize();
    // XP2 declaration 0x27c6720
    virtual const char * GetName() const;
    // XP2 declaration 0x27c6730
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27c6a50
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27c66f0
    static void RegisterEvents();
    // XP2 declaration 0x27c6710
    static void UnregisterEvents();
    // XP2 declaration 0x27c6ac0
    static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27c6ad0
    static void OnAiAdvisorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    Manager();
};

// Linux XP2 RVA 0x27c6b70
 inline Manager::Manager() = default;

} // namespace GameCore::Cache::PlayerAi::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerAi::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>, 3456>;
} // namespace GameCore::Cache::PlayerAi::EventStream
