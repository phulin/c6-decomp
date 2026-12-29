#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Game::Economic::EventStream {

enum class Type : uint { STREAM_TYPE = 181708483, };

} // namespace GameCore::Cache::Game::Economic::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Game::Economic::EventStream {

struct Entry {
    int m_iPlotID;
    GameCore::ImprovementTypes eImprovement;
};

} // namespace GameCore::Cache::Game::Economic::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::Game::Economic::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27489d0
    static uint Add(int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748a10
    static void Process(uint uiID);
    // XP2 declaration 0x2748a70
    static void Destroy(uint uiID);
    // XP2 declaration 0x2748a80
    static void Clear();
    // XP2 declaration 0x2748b40
    static void PublishUpdate(uint hEvent, int iPlotID, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2748770
    static void Initialize();
    // XP2 declaration 0x2748900
    static void Uninitialize();
    // XP2 declaration 0x2748920
    virtual const char * GetName() const;
    // XP2 declaration 0x2748930
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27487c0
    static void RegisterEvents();
    // XP2 declaration 0x2748910
    static void UnregisterEvents();
    // XP2 declaration 0x2748a90
    static void OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748ae0
    static void OnImprovementVisibilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748b10
    static void OnCorporationNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2748ac0
    static void OnEconomicManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Game::Economic::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
namespace GameCore::Cache::Game::Economic::EventStream {
#ifndef _MSC_VER
inline void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_EconomicManager_EventStream.cpp"),
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}
#endif
}
namespace GameCore::Cache::Game::Economic::EventStream {
inline const char * Manager::GetName() const {
    return "EconomicManager";
}
}
